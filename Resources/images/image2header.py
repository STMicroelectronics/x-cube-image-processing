# /*---------------------------------------------------------------------------------------------
#  * Copyright (c) 2025 STMicroelectronics.
#  * All rights reserved.
#  *
#  * This software is licensed under terms that can be found in the LICENSE file in
#  * the root directory of this software component.
#  * If no LICENSE file comes with this software, it is provided AS-IS.
#  *--------------------------------------------------------------------------------------------*/


from PIL import Image
import sys
import os

def image_to_c_array(image_path, array_name):
    img = Image.open(image_path)
    mode = img.mode
    width, height = img.size

    if mode == '1':
        # Binary image (1bpp)
        bpp = 'IMAGE_BPP_BINARY'
        pixels = list(img.getdata())
        bits = [1 if p > 0 else 0 for p in pixels]
        padded_width_bits = ((width + 31) // 32) * 32
        padded_row_bytes = padded_width_bits // 8
        packed_data = bytearray(padded_row_bytes * height)
        for y in range(height):
            for x in range(width):
                bit = bits[y * width + x]
                byte_index = y * padded_row_bytes + (x // 8)
                bit_in_byte = 7 - (x % 8)  # MSB first
                if bit:
                    packed_data[byte_index] |= (1 << bit_in_byte)
        data = ', '.join(f'0x{b:02X}' for b in packed_data)
        data_type = 'uint8_t'

    elif mode == 'L':
        # Grayscale image
        bpp = 'IMAGE_BPP_GRAYSCALE'
        pixels = list(img.getdata())
        data = ', '.join(str(p) for p in pixels)
        data_type = 'uint8_t'

    else:
        # Default to RGB888
        img = img.convert('RGB')
        bpp = 'IMAGE_BPP_RGB888'
        pixels = list(img.getdata())
        data = ', '.join(f'{b}, {g}, {r}' for (r, g, b) in pixels)
        data_type = 'uint8_t'

    return generate_c_code(array_name, width, height, bpp, data_type, data)

def binary_file_to_c_array(bin_path, width, height, array_name):
    padded_width_bits = ((width + 31) // 32) * 32
    padded_row_bytes = padded_width_bits // 8
    expected_size = padded_row_bytes * height

    with open(bin_path, 'rb') as f:
        data = f.read()

    if len(data) != expected_size:
        print(f"Warning: file size {len(data)} bytes does not match expected size {expected_size} bytes for {width}x{height} binary image with 32-bit line padding.")

    data_hex = ', '.join(f'0x{b:02X}' for b in data)
    bpp = 'IMAGE_BPP_BINARY'
    data_type = 'uint8_t'

    return generate_c_code(array_name, width, height, bpp, data_type, data_hex)

def detect_pnm_type_and_read(image_path):
    """
    Detects and reads ASCII (P2/P3) or binary (P5/P6) PGM/PPM files.
    Returns (width, height, bpp, data_type, data)
    """
    with open(image_path, 'rb') as f:
        header = f.readline().strip()
        if header not in [b'P2', b'P3', b'P5', b'P6']:
            raise ValueError("Unsupported PNM format")

        is_ascii = header in [b'P2', b'P3']
        is_gray = header in [b'P2', b'P5']
        is_color = header in [b'P3', b'P6']

        # Read comments and dimensions
        def read_non_comment_line():
            while True:
                line = f.readline()
                if not line:
                    raise ValueError("Unexpected EOF")
                line = line.strip()
                if line.startswith(b'#') or len(line) == 0:
                    continue
                return line

        dims_line = read_non_comment_line()
        width, height = map(int, dims_line.split())
        max_val = int(read_non_comment_line())

        if max_val > 255:
            raise ValueError("Only max_val <= 255 supported")

        if is_ascii:
            # Read ASCII pixels
            pixels = []
            while len(pixels) < (width * height * (3 if is_color else 1)):
                line = read_non_comment_line()
                pixels.extend(map(int, line.split()))
            if is_color:
                data = ', '.join(str(p) for p in pixels)
                bpp = 'IMAGE_BPP_RGB888'
                data_type = 'uint8_t'
            else:
                data = ', '.join(str(p) for p in pixels)
                bpp = 'IMAGE_BPP_GRAYSCALE'
                data_type = 'uint8_t'
        else:
            # Binary
            pixel_count = width * height * (3 if is_color else 1)
            raw = f.read(pixel_count)
            if len(raw) != pixel_count:
                raise ValueError("Unexpected EOF in pixel data")
            if is_color:
                # Convert to separate R,G,B
                data = ', '.join(str(b) for b in raw)
                bpp = 'IMAGE_BPP_RGB888'
                data_type = 'uint8_t'
            else:
                data = ', '.join(str(b) for b in raw)
                bpp = 'IMAGE_BPP_GRAYSCALE'
                data_type = 'uint8_t'

        return width, height, bpp, data_type, data

def asc_file_to_c_array_auto(asc_path, array_name):
    """
    Custom ASCII parser (e.g.: simple ASC format with width height then pixels)
    Automatically detects binary (0/1) or grayscale (0-255).
    """
    pixels = []
    width = height = None
    max_val = 0
    min_val = 255

    with open(asc_path, 'r') as f:
        lines = [line.strip() for line in f if line.strip() and not line.startswith('#')]

    if not lines:
        raise ValueError("Empty or invalid ASCII file")

    dims = lines[0].split()
    if len(dims) != 2:
        raise ValueError("The first line must contain width and height")
    width, height = map(int, dims)

    pixel_lines = lines[1:]
    if len(pixel_lines) < height:
        raise ValueError(f"Insufficient number of pixel lines: expected {height}, found {len(pixel_lines)}")

    for line in pixel_lines[:height]:
        vals = line.split()
        if len(vals) != width:
            raise ValueError(f"Incorrect number of pixels in a line: expected {width}, found {len(vals)}")
        row_pixels = list(map(int, vals))
        pixels.extend(row_pixels)
        max_val = max(max_val, max(row_pixels))
        min_val = min(min_val, min(row_pixels))

    if len(pixels) != width * height:
        raise ValueError("Incorrect total number of pixels")

    if max_val <= 1 and min_val >= 0:
        bpp = 'IMAGE_BPP_BINARY'
        padded_width_bits = ((width + 31) // 32) * 32
        padded_row_bytes = padded_width_bits // 8
        packed_data = bytearray(padded_row_bytes * height)
        for y in range(height):
            for x in range(width):
                bit = pixels[y * width + x]
                byte_index = y * padded_row_bytes + (x // 8)
                bit_in_byte = 7 - (x % 8)
                if bit:
                    packed_data[byte_index] |= (1 << bit_in_byte)
        data = ', '.join(f'0x{b:02X}' for b in packed_data)
        data_type = 'uint8_t'
    else:
        bpp = 'IMAGE_BPP_GRAYSCALE'
        data = ', '.join(str(p) for p in pixels)
        data_type = 'uint8_t'

    return generate_c_code(array_name, width, height, bpp, data_type, data)

def generate_c_code(array_name, width, height, bpp, data_type, data):
    return f"""#ifndef {array_name.upper()}_H
#define {array_name.upper()}_H

#include <stdint.h>

#define {array_name.upper()}_WIDTH {width}
#define {array_name.upper()}_HEIGHT {height}

const {data_type} {array_name}_data[] =
{{
    {data}
}};

const image_t {array_name} =
{{
    .w = {array_name.upper()}_WIDTH,
    .h = {array_name.upper()}_HEIGHT,
    .bpp = {bpp},
    .data = (uint8_t *){array_name}_data
}};

const image_item_t {array_name}_item =
{{
    .name = "{array_name}",
    .img = {array_name}
}};

#endif // {array_name.upper()}_H
"""

def save_c_header(image_path, output_dir, width=None, height=None):
    base_name = os.path.splitext(os.path.basename(image_path))[0]
    array_name = base_name.lower()
    ext = os.path.splitext(image_path)[1].lower()

    try:
        if ext == '.bin':
            if width is None or height is None:
                print("Error: For binary files, width and height must be specified.")
                sys.exit(1)
            c_code = binary_file_to_c_array(image_path, width, height, array_name)
        elif ext in ['.pgm', '.ppm']:
            width, height, bpp, data_type, data = detect_pnm_type_and_read(image_path)
            c_code = generate_c_code(array_name, width, height, bpp, data_type, data)
        elif ext == '.asc':
            c_code = asc_file_to_c_array_auto(image_path, array_name)
        else:
            # Try PIL for BMP, JPEG, PNG, etc.
            c_code = image_to_c_array(image_path, array_name)
    except Exception as e:
        print(f"Error processing image: {e}")
        sys.exit(1)

    output_path = os.path.join(output_dir, f"{array_name}.h")
    with open(output_path, 'w') as f:
        f.write(c_code)
    print(f"Header file generated: {output_path}")

if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("Usage: python img2header.py <image_path> <output_dir> [width height (for .bin files)]")
        sys.exit(1)

    image_path = sys.argv[1]
    output_dir = sys.argv[2]

    if image_path.lower().endswith('.bin'):
        if len(sys.argv) < 5:
            print("Error: For binary files, please specify width and height.")
            print("Usage: python img2header.py <binary_file> <output_dir> <width> <height>")
            sys.exit(1)
        width = int(sys.argv[3])
        height = int(sys.argv[4])
        save_c_header(image_path, output_dir, width, height)
    else:
        save_c_header(image_path, output_dir)
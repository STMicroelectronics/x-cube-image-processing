# Resize_CPU Example for STM32N6570-DK

## Overview

This project demonstrates image resizing techniques on the STM32N6570 Discovery Kit using CPU-based algorithms. It leverages the STM32 Image Processing Library (STM32IPL) to perform various resizing operations and displays the results on the on-board LCD.

## Features

- Image resizing: scale up, scale down, aspect ratio adjustment
- Support for multiple interpolation methods (nearest, bilinear, etc.)
- Visual comparison of original and resized images
- Touchscreen interaction for switching images or resizing modes (if available)
- Modular code for easy extension

## Hardware Requirements

- STM32N6570 Discovery Kit
- LCD display (on-board)
- ST-Link programmer/debugger

## Software Requirements

- STM32CubeIDE v1.18.1 or later
- STM32Cube_FW_N6 firmware package
- STM32IPL (Image Processing Library)

## How to Use

1. **Open the Project**  
   Launch STM32CubeIDE and open the `Resize_CPU` project located in `Examples/Resize_CPU/STM32CubeIDE`.

2. **Build the Project**  
   Compile the project using the IDE's build function.

3. **Load the Firmware**  
   Connect the STM32N6570-DK to your PC and load the binary using ST-Link.

4. **Run the Example**  
   The board will display original and resized images on the LCD.  
   Use the touchscreen to cycle through images and resizing modes.

## File Description

- `Inc/app.h` / `Src/app.c`: Application entry point
- `Inc/resize_cpu.h` / `Src/resize_cpu.c`: Image resizing algorithm implementations
- `Inc/main.h` / `Src/main.c`: Main program and hardware initialization
- `STM32CubeIDE/`: Project files for STM32CubeIDE

## Customization

- Add new images to the `Resources/images` folder and update the image list in `resize_cpu.c`.

## References

- [STM32N6570 Discovery Kit Documentation](https://www.st.com/en/evaluation-tools/stm32n6570-dk.html)
- [STM32 Image Processing Library](https://github.com/stmicroelectronics/stm32-mw-ipl)
- [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html)

## License

This project is licensed under the terms found in the LICENSE file in the root directory.
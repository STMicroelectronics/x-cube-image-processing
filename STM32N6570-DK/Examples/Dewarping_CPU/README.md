# Dewarping_CPU Example for STM32N6570-DK

## Overview

This project demonstrates image dewarping techniques on the STM32N6570 Discovery Kit using CPU-based algorithms. It showcases geometric transformations to correct lens distortion and remap images for improved visual quality, leveraging the STM32 Image Processing Library (STM32IPL).

## Features

- CPU-based image dewarping
- Customizable dewarping maps
- LCD display of original and dewarped images
- Touchscreen interaction for image selection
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
   Launch STM32CubeIDE and open the `Dewarping_CPU` project located in `Examples/Dewarping_CPU/STM32CubeIDE`.

2. **Build the Project**  
   Compile the project using the IDE's build function.

3. **Load the Firmware**  
   Connect the STM32N6570-DK to your PC and load the binary using ST-Link.

4. **Run the Example**  
   The board will display original and dewarped images on the LCD.  
   Use the touchscreen to cycle through images and dewarping modes.

## File Description

- `Inc/app.h` / `Src/app.c`: Application entry point
- `Inc/dewarping_cpu.h` / `Src/dewarping_cpu.c`: Dewarping algorithm implementations
- `Inc/dewarping_map.h`: Dewarping map definitions
- `Inc/main.h` / `Src/main.c`: Main program and hardware initialization
- `STM32CubeIDE/`: Project files for STM32CubeIDE

## Customization

- Add new images to the `Resources/images` folder and update the image list in `dewarping_cpu.c`. Image size must be
320 x 192.

## References

- [STM32N6570 Discovery Kit Documentation](https://www.st.com/en/evaluation-tools/stm32n6570-dk.html)
- [STM32 Image Processing Library](https://github.com/stmicroelectronics/stm32-mw-ipl)
- [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html)

## License

This project is licensed under the terms found in the LICENSE file in the root directory.
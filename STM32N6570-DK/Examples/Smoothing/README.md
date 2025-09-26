# Smoothing Example for STM32N6570-DK

## Overview

This project demonstrates image smoothing techniques on the STM32N6570 Discovery Kit using CPU-based algorithms. It leverages the STM32 Image Processing Library (STM32IPL) to apply various smoothing filters and displays the results on the on-board LCD.

## Features

- Image smoothing: mean, median, gaussian, and other filters
- Visual comparison of original and smoothed images
- Touchscreen interaction for switching images or smoothing modes (if available)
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
   Launch STM32CubeIDE and open the `Smoothing` project located in `Examples/Smoothing/STM32CubeIDE`.

2. **Build the Project**  
   Compile the project using the IDE's build function.

3. **Load the Firmware**  
   Connect the STM32N6570-DK to your PC and load the binary using ST-Link.

4. **Run the Example**  
   The board will display original and smoothed images on the LCD.  
   Use the touchscreen to cycle through images and smoothing modes.

## File Description

- `Inc/app.h` / `Src/app.c`: Application entry point
- `Inc/smoothing.h` / `Src/smoothing.c`: Smoothing filter implementations
- `Inc/main.h` / `Src/main.c`: Main program and hardware initialization
- `STM32CubeIDE/`: Project files for STM32CubeIDE

## Customization

- Add new images or smoothing algorithms in `smoothing.c`.
- Extend the project to support more filters or user interactions.

## References

- [STM32N6570 Discovery Kit Documentation](https://www.st.com/en/evaluation-tools/stm32n6570-dk.html)
- [STM32 Image Processing Library](https://github.com/stmicroelectronics/stm32-mw-ipl)
- [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html)

## License

This project is licensed under the terms found in the LICENSE file in
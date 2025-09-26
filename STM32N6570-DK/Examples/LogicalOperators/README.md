# LogicalOperators Example for STM32N6570-DK

## Overview

This project demonstrates logical image operations (AND, OR, XOR, NOT, etc.) on the STM32N6570 Discovery Kit. It uses the STM32 Image Processing Library (STM32IPL) to apply logical operators to images and display the results on the on-board LCD.

## Features

- Logical operations: AND, OR, XOR, NOT, etc.
- Visual comparison of original and processed images
- Touchscreen interaction for switching images or operations (if available)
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
   Launch STM32CubeIDE and open the `LogicalOperators` project located in `Examples/LogicalOperators/STM32CubeIDE`.

2. **Build the Project**  
   Compile the project using the IDE's build function.

3. **Load the Firmware**  
   Connect the STM32N6570-DK to your PC and load the binary using ST-Link.

4. **Run the Example**  
   The board will display original and processed images on the LCD.  
   Use the touchscreen to cycle through images and logical operations.

## File Description

- `Inc/app.h` / `Src/app.c`: Application entry point
- `Inc/logical_operators.h` / `Src/logical_operators.c`: Logical operator implementations
- `Inc/main.h` / `Src/main.c`: Main program and hardware initialization
- `STM32CubeIDE/`: Project files for STM32CubeIDE

## Customization

- Add new images to the `Resources/images` folder and update the image list in `logical_operators.c`.

## References

- [STM32N6570 Discovery Kit Documentation](https://www.st.com/en/evaluation-tools/stm32n6570-dk.html)
- [STM32 Image Processing Library](https://github.com/stmicroelectronics/stm32-mw-ipl)
- [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html)

## License

This project is licensed under the terms found in the LICENSE file in the root directory.
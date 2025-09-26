# DrawPolygon Example for STM32N6570-DK

## Overview

This project demonstrates polygon drawing and rendering techniques on the STM32N6570 Discovery Kit. It uses the STM32 Image Processing Library (STM32IPL) and the on-board LCD to display polygons and graphical primitives, providing a foundation for more advanced graphical applications.

## Features

- Drawing polygons with configurable vertices
- Displaying polygons and shapes on the LCD
- Touchscreen interaction for user input (if available)
- Modular code for easy extension and integration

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
   Launch STM32CubeIDE and open the `DrawPolygon` project located in `Examples/DrawPolygon/STM32CubeIDE`.

2. **Build the Project**  
   Compile the project using the IDE's build function.

3. **Load the Firmware**  
   Connect the STM32N6570-DK to your PC and load the binary using ST-Link.

4. **Run the Example**  
   The board will display polygons and shapes on the LCD.  
   Use the touchscreen to interact with the display or change polygon parameters.

## File Description

- `Inc/app.h` / `Src/app.c`: Application entry point
- `Inc/draw_polygon.h` / `Src/draw_polygon.c`: Polygon drawing and rendering logic
- `Inc/main.h` / `Src/main.c`: Main program and hardware initialization
- `STM32CubeIDE/`: Project files for STM32CubeIDE

## Customization

- Add new images to the `Resources/images` folder and update the image list in `draw_polygon.c`.
- Modify polygon parameters or add new shapes in `draw_polygon.c`.

## References

- [STM32N6570 Discovery Kit Documentation](https://www.st.com/en/evaluation-tools/stm32n6570-dk.html)
- [STM32 Image Processing Library](https://github.com/stmicroelectronics/stm32-mw-ipl)
- [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html)

## License

This project is licensed under the terms found in the LICENSE file in the root directory.
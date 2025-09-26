# Binarization Example for STM32N6570-DK

## Overview

This project demonstrates image binarization techniques on the STM32N6570 Discovery Kit. It showcases classic and adaptive binarization algorithms using sample images and the STM32 Image Processing Library (STM32IPL).

## Features

- Classic binarization (threshold-based)
- Adaptive mean, gaussian, and median binarization
- LCD display of original and processed images
- Profiling support for algorithm performance
- Modular code structure for easy extension

## Requirements

- STM32N6570 Discovery Kit
- STM32CubeIDE v1.18.1 or later
- STM32IPL and supporting BSP drivers (see STM32Cube_FW_N6)
- USB cable for programming/debugging

## How to Use

1. **Open the Project**  
   Launch STM32CubeIDE and open the `Examples/Binarization/STM32CubeIDE` project folder.

2. **Build the Project**  
   Click "Build" to compile the project.

3. **Load the Firmware**  
   Connect your STM32N6570-DK and click "Run" to load the firmware.

4. **Run the Example**  
   The LCD will display original and binarized images side by side. Use the touchscreen to cycle through images and algorithms.

## File Description

- `Inc/app.h`, `Src/app.c`: Application entry point
- `Inc/binarization.h`, `Src/binarization.c`: Binarization algorithms and example logic
- `Inc/main.h`, `Src/main.c`: Main program and hardware initialization
- `STM32CubeIDE/`: IDE project files and linker scripts

## Customization

- Add new images to the `Resources/images` folder and update the image list in `binarization.c`.

## References

- [STM32N6570 Discovery Kit Documentation](https://www.st.com/en/evaluation-tools/stm32n6570-dk.html)
- [STM32 Image Processing Library](https://github.com/stmicroelectronics/stm32-mw-ipl)
- [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html)

## License

This project is licensed under the terms found in the LICENSE file in the root directory.


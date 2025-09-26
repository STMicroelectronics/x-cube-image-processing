# Release Notes for x-cube-image-processing

## Purpose

This package is designed to simplify the use and integration of image processing functions in customer and partner projects with STM32 devices.
It demonstrates the capabilities of the stm32-ipl-mw library and also showcases how to leverage additional hardware IPs, such as the GPU, to accelerate certain computer vision features.


## Key features

- Image-processing algorithms and modules: filtering, CLAHE, resize, morphology, edge detection, Hough, Haar-based object detection, blob analysis, AprilTag, dewarping and geometric transforms
- Example applications and templates for `STM32N6570-DK` showing how to use the middleware
- Features examples that showcase GPU-accelerated functions.


## Software components

| Name                          | Version             | Release notes
|-----                          | -------             | -------------
| STM32 IPL Middleware          | V1.2.0              | [release notes](Middleware/stm32-mw-ipl/Release_Notes.html)
| NemaGFX Middleware (GPU)      | V1.4.17             | [release notes](Middleware/NemaGFX/doc/ChangeLog.md)
| CMSIS                         | V5.9.0              | [release notes](STM32Cube_FW_N6/Drivers/CMSIS/Documentation/index.html)
| STM32N6xx CMSIS Device        | V1.2.0              | [release notes](STM32Cube_FW_N6/Drivers/CMSIS/Device/ST/STM32N6xx/Release_Notes.html)
| STM32N6xx HAL/LL Drivers      | V1.2.0              | [release notes](STM32Cube_FW_N6/Drivers/STM32N6xx_HAL_Driver/Release_Notes.html)
| STM32N6570-DK BSP Drivers     | V1.2.0              | [release notes](STM32Cube_FW_N6/Drivers/BSP/STM32N6570-DK/Release_Notes.html)
| BSP Component aps256xx        | V1.0.6              | [release notes](STM32Cube_FW_N6/Drivers/BSP/Components/aps256xx/Release_Notes.html)
| BSP Component Common          | V7.3.0              | [release notes](STM32Cube_FW_N6/Drivers/BSP/Components/Common/Release_Notes.html)
| BSP Component mx66uw1g45g     | V1.1.0              | [release notes](STM32Cube_FW_N6/Drivers/BSP/Components/mx66uw1g45g/Release_Notes.html)
| BSP Component rk050hr18       | V1.0.1              | [release notes](STM32Cube_FW_N6/Drivers/BSP/Components/rk050hr18/Release_Notes.html)
| Fonts Utility                 | V2.0.3              | [release notes](STM32Cube_FW_N6/Utilities/Fonts/Release_Notes.html)
| lcd Utility                   | V2.2.0              | [release notes](STM32Cube_FW_N6/Utilities/lcd/Release_Notes.html)

## Update history

### V1.0.0 / September 2025

- Initial release

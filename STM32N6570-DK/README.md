# STM32N6570-DK — Image Processing Examples

  ## Overview
  This directory contains image processing example projects for the STM32N6570 Discovery Kit. Most examples use the STM32 Image Processing Library (STM32IPL) to demonstrate common computer vision algorithms and workflows. Results are typically shown on the on-board LCD and examples support touchscreen interaction when available.

  Several examples provide both CPU and hardware-accelerated implementations. When a function exists in both CPU and GPU variants the project names follow the pattern `<example>_CPU` or `<example>_GPU` to make the difference explicit (for instance `Resize_CPU` vs `Resize_GPU`). Some operations are further accelerated using MVE instructions; see the STM32IPL documentation in `Middleware/stm32-mw-ipl/README.md` for details about MVE and other optimized backends.

  The examples are modular and designed to be portable to other STM32 boards (Nucleo, custom boards) by adapting the BSP/HAL and project settings.

  ## Hardware Support

  - [STM32N6570-DK](https://www.st.com/en/evaluation-tools/stm32n6570-dk.html) discovery board


  ## Compiler Switches

  The projects support the following compiler switches to modify their behavior:

  - `DISABLE_DISPLAY`: This switch disables any display output. It is useful when running examples in environments where a screen is not available or needed.
  - `DISABLE_INTERACTIVE`: This switch disables user interaction and touchscreen, allowing the examples to run automatically without requiring any input.

  These switches can be used in combination to execute all examples without any user interaction or display output. This configuration is particularly useful for profiling and checksum verifications of the examples.

  - `IPL_DISABLE_MVE_ALL`: disables all MVE implementations. By default, the MVE implementation is enabled whenever available (see `Middleware/stm32-mw-ipl/README.md` for details).

  ## Included examples
  - `Binarization` — classic thresholding and adaptive binarization (mean / gaussian / median)
  - `Dewarping_CPU` — CPU-based geometric correction / remapping using dewarp maps
  - `Dewarping_GPU` — GPU-based geometric correction
  - `DrawPolygon` — polygon and primitive drawing demonstration
  - `LogicalOperators` — logical image operators (AND / OR / XOR / NOT)
  - `MorphologicalFilter` — erosion, dilation, opening, closing
  - `Resize_CPU` — CPU resizing algorithms (nearest, bilinear, ...)
  - `Resize_GPU` — GPU resizing algorithms (nearest, bilinear, ...)
  - `Smoothing` — smoothing filters (mean, median, gaussian)

  Each example includes `Inc/`, `Src/`, `STM32CubeIDE/` and a per-example `README.md`.


  ## Quick start
  1. Open the desired example in STM32CubeIDE: `Examples/<Example>/STM32CubeIDE`.
  2. Select the target MCU (if porting to a different board) and build the project.
  3. Connect the board (ST-Link) and flash the binary using STM32CubeIDE or STM32CubeProgrammer.
  4. Reset the board and follow on-screen instructions. Use the touchscreen (if present) to navigate images and modes.

  Refer to each example's `README.md` for algorithm-specific controls and notes.

  ## Customization & extension
  - Add new images in `Resources/images` (use `image2header.py` to convert into C headers when needed).
  - Create a new example under `Examples/<YourExample>/{Inc,Src,STM32CubeIDE,README.md}`.
  - Keep UI code (display/touch) separated from algorithm code for easier porting and testing.


  ## References
  - `STM32Cube_FW_N6/Documentation/STM32CubeN6GettingStarted.pdf`
  - `Middleware/stm32-mw-ipl/` — STM32IPL sources and documentation
  - STM32CubeIDE and STM32CubeProgrammer documentation on st.com

  ## License
  See license files at the repository root (`Package_license.md`, `LICENSE.md`) and `STM32Cube_FW_N6/Package_license.md` for details.



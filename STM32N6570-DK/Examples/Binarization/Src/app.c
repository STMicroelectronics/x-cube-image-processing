/**
 ******************************************************************************
 * @file    app.c
 * @author  GPM Application Team
 *
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

#include "app.h"
#include "binarization.h"


#define IMLIB_MEM_SIZE 256 * 1024

__attribute__ ((aligned (32)))
uint8_t stm32_imlib_mem[IMLIB_MEM_SIZE];


/**
 * @brief Runs the image binarization example application.
*/
void app_run(void)
{
  STM32Ipl_InitLib(stm32_imlib_mem, sizeof(stm32_imlib_mem));

  assert( ShowDemoPage("Image Binarization") != 0 );

  while (1)
  {
    binarization_classic();
    binarization_adaptiveMean();
    binarization_adaptiveGaussian();
    binarization_adaptiveMedian();
  }
}

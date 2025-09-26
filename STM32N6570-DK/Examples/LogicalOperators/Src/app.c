/**
 ******************************************************************************
 * @file    app.c
 * @author  GPM Application Team
 *
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2024 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

#include "app.h"
#include "logical_operators.h"


#define IMLIB_MEM_SIZE 256 * 1024

__attribute__ ((aligned (32)))
uint8_t stm32_imlib_mem[IMLIB_MEM_SIZE];

/**
 * @brief
 */
void app_run(void)
{
  STM32Ipl_InitLib(stm32_imlib_mem, sizeof(stm32_imlib_mem));

  assert( ShowDemoPage("Image Logical Operators") != 0 );

  while (1)
  {
    logical_operators();
  }
}

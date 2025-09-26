/**
 ******************************************************************************
 * @file    smoothing.h
 * @author  GPM Application Team
 * @brief   Smoothing example header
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef SMOOTHING_H
#define SMOOTHING_H

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported types ------------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported macros ------------------------------------------------------------*/

/* Exported functions ---------------------------------------------------------*/
void gaussian_smoothing(void);
void mean_smoothing(void);
void median_smoothing(void);
void morph_smoothing(void);

#endif /* SMOOTHING_H */

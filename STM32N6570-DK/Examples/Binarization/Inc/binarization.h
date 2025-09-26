/**
 ******************************************************************************
 * @file    binarization.h
 * @author  AIS Application Team
 * @brief   Binarization example header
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

#ifndef BINARIZATION_H
#define BINARIZATION_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  Classic binarization demo.
 */
void binarization_classic(void);

/**
 * @brief  Adaptive mean binarization demo.
 */
void binarization_adaptiveMean(void);

/**
 * @brief  Adaptive gaussian binarization demo.
 */
void binarization_adaptiveGaussian(void);

/**
 * @brief  Adaptive median binarization demo.
 */
void binarization_adaptiveMedian(void);

#ifdef __cplusplus
}
#endif

#endif /* BINARIZATION_H */

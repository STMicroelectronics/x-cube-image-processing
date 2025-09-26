/**
 ******************************************************************************
 * @file   binarization.c
 * @author GPM Application Team
 * @brief  Binarization example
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

#include "stm32n6570_discovery_lcd.h"
#include "stm32_lcd.h"
#include "stm32ipl.h"
#include "img_proc_common.h"
#include "binarization.h"

#include  "img040_320x192_08.h"         /* Parrot. */
#include  "img070_320x192_08_gra.h"     /* Chess. */
#include  "img020_320x192_24.h"         /* Bee. */
#include  "img45_320x192_24.h"          /* STM32 image processing */

const image_item_t* images[] =
{
  &img040_320x192_08_item,
  &img070_320x192_08_gra_item,
  &img020_320x192_24_item,
  &img45_320x192_24_item
};

/**
 * @brief  Function pointer type for binarization operations.
 */
typedef stm32ipl_err_t (*binarization_func_t)(image_t *img, void *params);

/* static functions prototypes */
static stm32ipl_err_t binarization_wrapper(image_t *img, void *params);
static stm32ipl_err_t adaptive_mean_wrapper(image_t *img, void *params);
static stm32ipl_err_t adaptive_gaussian_wrapper(image_t *img, void *params);
static stm32ipl_err_t adaptive_median_wrapper(image_t *img, void *params);
static void generic_binarization_example(const char *exampleTitle, binarization_func_t func, const char *func_name, void *params);

/**
 * @brief  Classic binarization example.
 */
void binarization_classic(void)
{
  color_thresholds_list_lnk_data_t redlab;
  redlab.LMin = 0;
  redlab.LMax = 100;
  redlab.AMin = 0;
  redlab.AMax = 127;
  redlab.BMin = 0;
  redlab.BMax = 127;

  list_t thresholds;
  list_init(&thresholds, sizeof(color_thresholds_list_lnk_data_t));
  list_push_back(&thresholds, &redlab);

  generic_binarization_example(
    "Image Binarization Example",
    binarization_wrapper,
    "STM32Ipl_Binary",
    &thresholds
  );

  list_free(&thresholds);
}

/**
 * @brief  Adaptive mean binarization example.
 */
void binarization_adaptiveMean(void)
{
  generic_binarization_example(
    "Image Adaptive Mean Binarization Example",
    adaptive_mean_wrapper,
    "STM32Ipl_MeanFilter",
    NULL
  );
}

/**
 * @brief  Adaptive gaussian binarization example.
 * @retval int 0 on success, 1 on error.
 */
void binarization_adaptiveGaussian(void)
{
  generic_binarization_example(
    "Image Adaptive Gaussian Binarization Example",
    adaptive_gaussian_wrapper,
    "STM32Ipl_Gaussian",
    NULL
  );
}

/**
 * @brief  Adaptive median binarization example.
 */
void binarization_adaptiveMedian(void)
{
  generic_binarization_example(
    "Image Adaptive Median Binarization Example",
    adaptive_median_wrapper,
    "STM32Ipl_MedianFilter",
    NULL
  );
}


/**
 * @brief  Wrapper for classic binarization.
 * @param  img Pointer to the image to be processed.
 * @param  params Pointer to the thresholds list.
 * @retval stm32ipl_err_t Error code.
 */
static stm32ipl_err_t binarization_wrapper(image_t *img, void *params)
{
  list_t *thresholds = (list_t *)params;
  return STM32Ipl_Binary(img, img, thresholds, false, false, NULL);
}

/**
 * @brief  Wrapper for adaptive mean binarization.
 * @param  img Pointer to the image to be processed.
 * @param  params Unused.
 * @retval stm32ipl_err_t Error code.
 */
static stm32ipl_err_t adaptive_mean_wrapper(image_t *img, void *params)
{
  (void)params;
  return STM32Ipl_MeanFilter(img, 1, true, 0, false, NULL);
}

/**
 * @brief  Wrapper for adaptive gaussian binarization.
 * @param  img Pointer to the image to be processed.
 * @param  params Unused.
 * @retval stm32ipl_err_t Error code.
 */
static stm32ipl_err_t adaptive_gaussian_wrapper(image_t *img, void *params)
{
  (void)params;
  return STM32Ipl_Gaussian(img, 1, true, false, NULL);
}

/**
 * @brief  Wrapper for adaptive median binarization.
 * @param  img Pointer to the image to be processed.
 * @param  params Unused.
 * @retval stm32ipl_err_t Error code.
 */
static stm32ipl_err_t adaptive_median_wrapper(image_t *img, void *params)
{
  (void)params;
  return STM32Ipl_MedianFilter(img, 1, 0.5, true, 0, false, NULL);
}

/**
 * @brief  Generic binarization/adaptive binarization example function.
 *         Applies the specified binarization function to all images.
 * @param  exampleTitle Title to display for the example.
 * @param  bin_func Function pointer to the binarization operation.
 * @param  params Pointer to parameters for the binarization function.
 * @retval int 0 on success, 1 on error.
 */
static void generic_binarization_example(const char *exampleTitle, binarization_func_t func, const char *func_name, void *params)
{
  uint32_t screenWidth;
  uint32_t screenHeight;
  image_t img;

  BSP_LCD_GETXSIZE(0, &screenWidth);
  BSP_LCD_GETYSIZE(0, &screenHeight);

  uint16_t numImages = sizeof(images) / sizeof(images[0]);
  assert(numImages > 0 &&
         images[0] != NULL &&
         images[0]->img.w > 0 &&
         images[0]->img.h > 0 &&
         images[0]->img.data != NULL);

  for (uint16_t i = 0; i < numImages; i++)
  {
    if (images[i] == NULL)
    {
      printf("Image pointer at index %u is NULL\n", i);
      continue;
    }

    const image_t* const_img = &images[i]->img;
    if (const_img->w == 0 || const_img->h == 0 || const_img->data == NULL)
    {
      printf("Invalid image data at index %u\n", i);
      continue;
    }

    if (STM32Ipl_AllocData(&img, const_img->w, const_img->h, (image_bpp_t) const_img->bpp) != stm32ipl_err_Ok)
    {
      ShowError("Error: out of memory.");
      assert(0);
    }
    if (stm32ipl_err_Ok == STM32Ipl_Clone(const_img, &img))
    {
      ShowDemoTitle(exampleTitle);

      uint32_t hOffset = (screenWidth - 2 * img.w) / 3;
      uint32_t vOffset = (screenHeight - img.h) / 2;

      DrawScreen_DMA2D(&img, hOffset, vOffset);
      UTIL_LCD_DISPLAYSTRINGAT(hOffset, vOffset + img.h, (uint8_t*)ORIGINAL_TEXT, LEFT_MODE);

      USE_PROFILING_EXT(func_name, images[i]->name, img,
        func(&img, params);
      );

      DrawScreen_DMA2D(&img, hOffset + img.w + hOffset, vOffset);
      UTIL_LCD_DISPLAYSTRINGAT(hOffset + img.w + hOffset, vOffset + img.h, (uint8_t*)OUTPUT_TEXT, LEFT_MODE);

      STM32Ipl_ReleaseData(&img);
    }
    else
    {
      ShowError("Error: cannot clone image.");
    }

    WaitForTouch();
  }
}

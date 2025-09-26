/**
 ******************************************************************************
 * @file    smoothing.c
 * @author  GPM Application Team
 * @brief   Smoothing example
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
#include "smoothing.h"

#define COL(x) ((x) * (((sFONT *)UTIL_LCD_GetFont())->Width))

#include  "img020_192x256_8_gray.h"      /* Bee. */
#include  "img020_288x384_8_gray.h"      /* Bee. */
#include  "img040_320x192_08.h"         /* Parrot. */
#include  "img040_192x256_8_gray.h"     /* Parrot. */
#include  "img040_288x384_8_gray.h"     /* Parrot. */
#include  "img070_320x192_08_gra.h"     /* Chess. */
#include  "img070_192x256_08_gra.h"     /* Chess. */
#include  "img070_288x384_08_gra.h"     /* Chess. */
#include  "img020_320x192_24.h"          /* Bee. */

const image_item_t* images[] =
{
  &img020_192x256_8_gray_item,
  &img020_288x384_8_gray_item,
  &img040_320x192_08_item,
  &img040_192x256_8_gray_item,
  &img040_288x384_8_gray_item,
  &img070_320x192_08_gra_item,
  &img070_192x256_08_gra_item,
  &img070_288x384_08_gra_item,
  &img020_320x192_24_item
};

/**
 * @brief  Function pointer type for smoothing operations.
 */
typedef stm32ipl_err_t (*smoothing_func_t)(image_t *img);

/* Static function prototypes */
static void DrawKernel(int *kernel, uint8_t ksizeRow, uint8_t ksizeCol, uint16_t x, uint16_t line);
static stm32ipl_err_t apply_gaussian(image_t *img);
static stm32ipl_err_t apply_mean(image_t *img);
static stm32ipl_err_t apply_median(image_t *img);
static void generic_smoothing(const char* demoTitle, smoothing_func_t smoothing_func);

/**
 * @brief  Applies Gaussian smoothing to all images and displays the results.
 */
void gaussian_smoothing(void)
{
  generic_smoothing("Image Gaussian Smoothing Demo", apply_gaussian);
}

/**
 * @brief  Applies mean filter smoothing to all images and displays the results.
 */
void mean_smoothing(void)
{
  generic_smoothing("Image Mean Smoothing Demo", apply_mean);
}

/**
 * @brief  Applies median filter smoothing to all images and displays the results.
 */
void median_smoothing(void)
{
  generic_smoothing("Image Median Smoothing Demo", apply_median);
}



/**
 * @brief  Applies morphological smoothing (emboss effect) to all images and displays the results.
 */
void morph_smoothing(void)
{
  uint32_t screenWidth;
  uint32_t screenHeight;
  image_t img;
  image_t auxImg;
  int kernel[9];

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

    ShowDemoTitle("Image Emboss Example");

    if (STM32Ipl_AllocData(&img, const_img->w, const_img->h, (image_bpp_t) const_img->bpp) != stm32ipl_err_Ok)
    {
      ShowError("Error: out of memory.");
      assert(0);
    }
    if (stm32ipl_err_Ok == STM32Ipl_Clone(const_img, &img))
    {
      uint32_t hOffset = (screenWidth - 2 * img.w) / 3;
      uint32_t vOffset = (screenHeight - img.h) / 2;

      DrawScreen_DMA2D(&img, hOffset, vOffset);
      UTIL_LCD_DISPLAYSTRINGAT(hOffset, vOffset - LINE(1), (uint8_t*)ORIGINAL_TEXT, LEFT_MODE);

      if (STM32Ipl_AllocData(&auxImg, img.w, img.h, (image_bpp_t) img.bpp) != stm32ipl_err_Ok)
      {
        ShowError("Error: out of memory.");
      }
      if (stm32ipl_err_Ok == STM32Ipl_Clone(&img, &auxImg))
      {
        /* Set the kernel. */
        kernel[0] = -1;
        kernel[1] = -1;
        kernel[2] = 0;
        kernel[3] = -1;
        kernel[4] = 0;
        kernel[5] = 1;
        kernel[6] = 0;
        kernel[7] = 1;
        kernel[8] = 1;

        /* Convolution with kernel. */
        USE_PROFILING(images[i]->name, auxImg, \
          STM32Ipl_Morph(&auxImg, 1, (int32_t *)kernel, 0, 0, false, 0, false, NULL);\
        );

        if(screenHeight > (uint32_t) 2 * img.h)
          vOffset = (screenHeight - 2 * img.h) / 3;
        else
          vOffset = (screenHeight - img.h) / 2;

        DrawScreen_DMA2D(&auxImg, 2 * hOffset + img.w, vOffset);

        DrawKernel(kernel, 3, 3, 10, 16);

        UTIL_LCD_DISPLAYSTRINGAT(10 + COL(5), LINE(15), (uint8_t*)"k1", LEFT_MODE);
        UTIL_LCD_DISPLAYSTRINGAT(screenWidth - hOffset + 4, vOffset, (uint8_t*)"out", LEFT_MODE);
        UTIL_LCD_DISPLAYSTRINGAT(screenWidth - hOffset + 4, vOffset + LINE(1), (uint8_t*)"k1", LEFT_MODE);

        STM32Ipl_ReleaseData(&auxImg);
      }

      /* Change the kernel. */
      kernel[0] = 1;
      kernel[1] = 1;
      kernel[2] = 0;
      kernel[3] = 1;
      kernel[4] = 0;
      kernel[5] = -1;
      kernel[6] = 0;
      kernel[7] = -1;
      kernel[8] = -1;

      /* Convolution with kernel. */
      USE_PROFILING(images[i]->name, img, \
        STM32Ipl_Morph(&img, 1, (int32_t *)kernel, 0, 0, false, 0, false, NULL);\
      );

      DrawScreen_DMA2D(&img, 2 * hOffset + img.w, 2 * vOffset + img.h);

      DrawKernel(kernel, 3, 3, 10 + COL(13), 16);

      UTIL_LCD_DISPLAYSTRINGAT(10 + COL(18), LINE(15), (uint8_t*)"k2", LEFT_MODE);
      UTIL_LCD_DISPLAYSTRINGAT(screenWidth - hOffset + 4, 2 * vOffset + img.h, (uint8_t*)"out", LEFT_MODE);
      UTIL_LCD_DISPLAYSTRINGAT(screenWidth - hOffset + 4, 2 * vOffset + img.h + LINE(1), (uint8_t*)"k2", LEFT_MODE);

      STM32Ipl_ReleaseData(&img);
    }
    else
    {
      ShowError("Error: cannot clone image.");
    }

    WaitForTouch();
  }
}


/**
 * @brief  Draws a kernel matrix on the LCD.
 * @param  kernel Pointer to the kernel data.
 * @param  ksizeRow Number of rows in the kernel.
 * @param  ksizeCol Number of columns in the kernel.
 * @param  x X position on the LCD.
 * @param  line Line number on the LCD.
 */
static void DrawKernel(int *kernel, uint8_t ksizeRow, uint8_t ksizeCol, uint16_t x, uint16_t line)
{
  char kstr[128];
  int length = 0;
  int val = 0;

  for (uint8_t i = 0; i < ksizeRow; i++)
  {
    uint16_t idxrow = i * ksizeRow;
    for (uint8_t j = 0; j < ksizeCol; j++)
    {
      val = kernel[idxrow + j];
      if (val >= 0)
        length += sprintf(kstr + length," %d  ", kernel[idxrow + j]);
      else
        length += sprintf(kstr + length,"%d  ", kernel[idxrow + j]);
    }

    length -= 2;
    sprintf(kstr + length," ");

    UTIL_LCD_DISPLAYSTRINGAT(x, LINE(line + i), (uint8_t*)kstr, LEFT_MODE);
    length = 0;
  }
}

/**
 * @brief  Applies Gaussian smoothing to the image.
 * @param  img Pointer to the image to be processed.
 * @retval stm32ipl_err_t Error code.
 */
static stm32ipl_err_t apply_gaussian(image_t *img)
{
  return STM32Ipl_Gaussian(img, 2, false, false, NULL);
}

/**
 * @brief  Applies mean filter smoothing to the image.
 * @param  img Pointer to the image to be processed.
 * @retval stm32ipl_err_t Error code.
 */
static stm32ipl_err_t apply_mean(image_t *img)
{
  return STM32Ipl_MeanFilter(img, 1, false, 0, false, NULL);
}

/**
 * @brief  Applies median filter smoothing to the image.
 * @param  img Pointer to the image to be processed.
 * @retval stm32ipl_err_t Error code.
 */
static stm32ipl_err_t apply_median(image_t *img)
{
  return STM32Ipl_MedianFilter(img, 1, 0.5f, false, 0, false, NULL);
}

/**
 * @brief  Generic smoothing function for images.
 *         Applies the specified smoothing function to all images in the list.
 * @param  demoTitle Title to display for the demo.
 * @param  smoothing_func Function pointer to the smoothing operation.
 */
static void generic_smoothing(const char* demoTitle, smoothing_func_t smoothing_func)
{
  uint32_t screenWidth, screenHeight;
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
      ShowDemoTitle(demoTitle);

      uint32_t hOffset = (screenWidth - 2 * img.w) / 3;
      uint32_t vOffset = (screenHeight - img.h) / 2;

      DrawScreen_DMA2D(&img, hOffset, vOffset);
      UTIL_LCD_DISPLAYSTRINGAT(hOffset, vOffset + img.h, (uint8_t*)ORIGINAL_TEXT, LEFT_MODE);

      USE_PROFILING(images[i]->name, img, \
        smoothing_func(&img); \
      );

      DrawScreen_DMA2D(&img, 2 * hOffset + img.w, vOffset);
      UTIL_LCD_DISPLAYSTRINGAT(2 * hOffset + img.w, vOffset + img.h, (uint8_t*)OUTPUT_TEXT, LEFT_MODE);

      STM32Ipl_ReleaseData(&img);
    }
    else
    {
      ShowError("Error: cannot clone image.");
    }

    WaitForTouch();
  }
}

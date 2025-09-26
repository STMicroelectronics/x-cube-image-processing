/**
 ******************************************************************************
 * @file    morphological_filter.c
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
#include <stdint.h>
#include <assert.h>
#include <stdio.h>
#include "img_proc_common.h"
#include "morphological_filter.h"

#include  "img020_160x96_24.h"  /* Bee. */
#include  "img040_160x96_24.h"  /* Parrot. */
#include  "img31_160x96_24.h"   /* ST logo. */

const image_item_t* images[] =
{
  &img020_160x96_24_item,
  &img040_160x96_24_item,
  &img31_160x96_24_item,
};


/**
 * @brief Applies a morphological filter to an image.
 *
 * This function performs morphological operations (such as erosion, dilation, opening, or closing)
 * on the input image data. The specific operation and parameters are determined by the implementation.
 * Morphological filters are commonly used in image processing to remove noise, separate objects,
 * and enhance image structures.
 *
 */
void morphological_filter(void)
{
  uint32_t screenWidth;
  uint32_t screenHeight;
  image_t img = {0};
  image_t auxImg = {0};
  color_thresholds_list_lnk_data_t redLab;
  list_t thresholds;
  uint8_t thresholdK;
  uint8_t kSize = 2;

  BSP_LCD_GETXSIZE(0, &screenWidth);
  BSP_LCD_GETYSIZE(0, &screenHeight);


  redLab.LMin = 0;
  redLab.LMax = 100;
  redLab.AMin = 0;
  redLab.AMax = 127;
  redLab.BMin = 0;
  redLab.BMax = 127;

  list_init(&thresholds, sizeof(color_thresholds_list_lnk_data_t));
  list_push_back(&thresholds, &redLab);

  thresholdK = (((kSize * 2) + 1) * ((kSize * 2) + 1)) - 1;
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
      continue; /* Skip invalid image */
    }

    const image_t* const_img = &images[i]->img;
    if (const_img->w == 0 || const_img->h == 0 || const_img->data == NULL)
    {
      printf("Invalid image data at index %u\n", i);
      continue; /* Skip invalid image */
    }
    img = *const_img;

    ShowDemoTitle("Image Morphological Operators 1/2 Example");

      uint32_t hOffset = (screenWidth - 2 * img.w) / 3;
      uint32_t vOffset = (screenHeight - 3 * img.h) / 4;

      /* Show original image.*/
      DrawScreen_DMA2D(&img, hOffset, vOffset);
      UTIL_LCD_DISPLAYSTRINGAT(hOffset, vOffset + img.h, (uint8_t*)ORIGINAL_TEXT, LEFT_MODE);

      if (stm32ipl_err_Ok == STM32Ipl_Clone(&img, &auxImg))
      {
        /* Show binary image.*/
        USE_PROFILING(images[i]->name, img, \
        STM32Ipl_Binary(&img, &auxImg, &thresholds, false, false, NULL);\
        );

        DrawScreen_DMA2D(&auxImg, hOffset + auxImg.w + hOffset, vOffset);
        UTIL_LCD_DISPLAYSTRINGAT(hOffset + auxImg.w + hOffset, vOffset + auxImg.h, (uint8_t*)"binarization", LEFT_MODE);

        hOffset = (screenWidth - 3 * img.w) / 4;
        vOffset += img.h + 40;

        /* Show dilated image.*/
        USE_PROFILING(images[i]->name, auxImg, \
        STM32Ipl_Dilate(&auxImg, kSize, 2, NULL);\
        );
        DrawScreen_DMA2D(&auxImg, hOffset, vOffset);
        UTIL_LCD_DISPLAYSTRINGAT(hOffset, vOffset + auxImg.h, (uint8_t *)"dilation", LEFT_MODE);

        /* Show dilated + eroded image.*/
        USE_PROFILING(images[i]->name, auxImg, \
        STM32Ipl_Erode(&auxImg, kSize, thresholdK - 2, NULL);\
        );
        DrawScreen_DMA2D(&auxImg, hOffset + auxImg.w + hOffset, vOffset);
        UTIL_LCD_DISPLAYSTRINGAT(hOffset + auxImg.w + hOffset, vOffset + auxImg.h, (uint8_t*)"dil.+eros.", LEFT_MODE);


        /* create closed image from binary image */
        STM32Ipl_Binary(&img, &auxImg, &thresholds, false, false, NULL);
        USE_PROFILING(images[i]->name, auxImg, \
        STM32Ipl_Close(&auxImg, kSize, 2, NULL);\
        );
        DrawScreen_DMA2D(&auxImg, hOffset + auxImg.w + hOffset + auxImg.w + hOffset, vOffset);
        UTIL_LCD_DISPLAYSTRINGAT(hOffset + auxImg.w + hOffset + auxImg.w + hOffset, vOffset + auxImg.h, (uint8_t*)"closing", LEFT_MODE);

        vOffset += img.h + 40;

        /* Create eroded image from binary image.*/
        STM32Ipl_Binary(&img, &auxImg, &thresholds, false, false, NULL);
        USE_PROFILING(images[i]->name, auxImg, \
        STM32Ipl_Erode(&auxImg, kSize, thresholdK - 2, NULL);\
        );
        DrawScreen_DMA2D(&auxImg, hOffset, vOffset);
        UTIL_LCD_DISPLAYSTRINGAT(hOffset, vOffset + auxImg.h, (uint8_t*)"erosion", LEFT_MODE);

        /* Show eroded + dilated image.*/
        USE_PROFILING(images[i]->name, auxImg, \
        STM32Ipl_Dilate(&auxImg, kSize, 2, NULL);\
        );
        DrawScreen_DMA2D(&auxImg, hOffset + auxImg.w + hOffset, vOffset);
        UTIL_LCD_DISPLAYSTRINGAT(hOffset + auxImg.w + hOffset, vOffset + auxImg.h, (uint8_t*)"eros.+dil.", LEFT_MODE);

        /* Create Opened image from binary image.*/
        STM32Ipl_Binary(&img, &auxImg, &thresholds, false, false, NULL);
        USE_PROFILING(images[i]->name, auxImg, \
        STM32Ipl_Open(&auxImg, kSize, 2, NULL);\
        );
        DrawScreen_DMA2D(&auxImg, hOffset + auxImg.w + hOffset + auxImg.w + hOffset, vOffset);
        UTIL_LCD_DISPLAYSTRINGAT(hOffset + auxImg.w + hOffset + auxImg.w + hOffset, vOffset + auxImg.h, (uint8_t*)"opening", LEFT_MODE);

        STM32Ipl_ReleaseData(&auxImg);
       }
      else
        ShowError("Error: out of memory.");

    WaitForTouch();
  }

  list_free(&thresholds);

}


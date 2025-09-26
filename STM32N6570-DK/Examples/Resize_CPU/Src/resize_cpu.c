/**
 ******************************************************************************
 * @file    resize_cpu.c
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
#include "img_proc_common.h"
#include "resize_cpu.h"

#include "img020_320x192_24.h"
#include "img040_288x384_8_gray.h"
#include "img020_192x256_8_gray.h"
#include "img020_288x384_8_gray.h"
#include "img040_320x192_08.h"
#include "img070_320x192_08_gra.h"

const image_item_t* images[] =
{
  &img020_320x192_24_item,
  &img040_288x384_8_gray_item,
  &img020_192x256_8_gray_item,
  &img020_288x384_8_gray_item,
  &img040_320x192_08_item,
  &img070_320x192_08_gra_item,
};



/**
  * @brief  Performs CPU-based image resizing demo.
  *         For each image in the global `images` array, this function:
  *           - displays the demo title,
  *           - shows the original image with a red rectangle on a region of interest (ROI),
  *           - allocates a destination image scaled to 50% of the original size,
  *           - applies bilinear (if available) and nearest neighbor resizing,
  *           - displays the resized images with labels,
  *           - releases allocated memory,
  *           - waits for touch input before proceeding to the next image.
  *
  * @note   Bilinear resizing requires the MVE feature to be enabled.
  * @note   Uses STM32-specific functions for display and image handling.
  *
  * @retval None.
  */
void resize_cpu(void)
{
  uint32_t screenWidth;
  uint32_t screenHeight;
  image_t srcImg;
  image_t dstImg;
  float xScale = 0.5f;
  float yScale = 0.5f;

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
    ShowDemoTitle("Image Resize Example");

    /* Copy image_t from image_item_t */
    srcImg = images[i]->img;

    /* Get image name from image_item_t */
    const char* imgName = images[i]->name;

    uint32_t hOffset = (screenWidth - 2 * srcImg.w) / 3;
    uint32_t vOffset = (screenHeight - srcImg.h) / 2;
    rectangle_t roi;
    rectangle_t dst_roi;

    roi.x = srcImg.w / 4;
    roi.y = srcImg.h / 4;
    roi.w = 100;
    roi.h = 100;

    DrawScreen_DMA2D(&srcImg, hOffset, vOffset);
    UTIL_LCD_DISPLAYSTRINGAT(hOffset, vOffset + srcImg.h, (uint8_t*)ORIGINAL_TEXT, LEFT_MODE);
    DrawRect(roi.x + hOffset, roi.y + vOffset, roi.w, roi.h, UTIL_LCD_COLOR_RED);

   assert(STM32Ipl_AllocData(&dstImg,
                            (uint32_t)(srcImg.w * xScale),
                            (uint32_t)(srcImg.h * yScale),
                            (image_bpp_t)srcImg.bpp) == stm32ipl_err_Ok);
    dst_roi.x = 0;
    dst_roi.y = 0;
    dst_roi.w = dstImg.w;
    dst_roi.h = dstImg.h;

    stm32ipl_err_t err;

#ifdef IPL_RESIZE_HAS_MVE
    /* Bilinear algo is only available when MVE feature is enabled */
    if ((dstImg.bpp == IMAGE_BPP_RGB888) || (dstImg.bpp == IMAGE_BPP_GRAYSCALE))
    {
      USE_PROFILING_RET(imgName, err, dstImg,
          STM32Ipl_Resize_Roi(&srcImg, &roi, &dstImg, &dst_roi, RESIZE_BILINEAR);
      );
      if (err == stm32ipl_err_Ok)
      {
        DrawScreen_DMA2D(&dstImg, hOffset + srcImg.w + hOffset + dstImg.w, vOffset);
        UTIL_LCD_DISPLAYSTRINGAT(hOffset + srcImg.w + hOffset + dstImg.w, vOffset + dstImg.h, (uint8_t*)"Bilinear", LEFT_MODE);
      }
    }
#endif

    USE_PROFILING_RET(imgName, err, dstImg,
        STM32Ipl_Resize_Roi(&srcImg, &roi, &dstImg, &dst_roi, RESIZE_NEAREST);
    );

    if (err == stm32ipl_err_Ok)
    {
      DrawScreen_DMA2D(&dstImg, hOffset + srcImg.w + hOffset, vOffset);
      UTIL_LCD_DISPLAYSTRINGAT(hOffset + srcImg.w + hOffset, vOffset + dstImg.h, (uint8_t*)"Nearest", LEFT_MODE);
    }
    else
    {
      ShowError("Resize error");
    }

    STM32Ipl_ReleaseData(&dstImg);
    WaitForTouch();
  }

}

/**
 ******************************************************************************
 * @file    resize_gpu.c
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

#include "resize_gpu.h"

#include <assert.h>

#include "img_proc_common.h"

#include "nema_core.h"
#include "nema_error.h"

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
static nema_cmdlist_t cl;

void nema_enable_tiling(int);

static void GPU_Resize_subrect_fit(uint8_t *src, uint8_t *dst, int src_w, int src_h, int dst_w,
                                   int dst_h, int roi_x, int roi_y, int roi_w, int roi_h, int nema_format,
                                   int nema_filter_mode)
{
  nema_bind_dst_tex((uintptr_t) dst, dst_w, dst_h, nema_format, -1);
  nema_set_clip(0, 0, dst_w, dst_h);
  nema_enable_tiling(1);
  nema_set_blend_blit(NEMA_BL_SRC);
  nema_bind_src_tex((uintptr_t) src, src_w, src_h, nema_format, -1, nema_filter_mode);

  nema_blit_subrect_fit(0, 0, dst_w, dst_h, roi_x, roi_y, roi_w, roi_h);

  nema_cl_submit(&cl);
  nema_cl_wait(&cl);
  HAL_ICACHE_Invalidate();

  assert(!nema_get_error());
}

static stm32ipl_err_t GPU_Resize_roi(const image_t *src, const rectangle_t *roi, image_t *dst, resize_algo_t algo)
{
  int nema_filter_mode = algo == RESIZE_NEAREST ? NEMA_FILTER_PS : NEMA_FILTER_BL;
  int nema_format = src->bpp == IMAGE_BPP_RGB565 ? NEMA_RGB565 : NEMA_L8;

  assert(src->bpp == dst->bpp);
  assert(src->bpp == IMAGE_BPP_RGB565 || src->bpp == IMAGE_BPP_GRAYSCALE);

  /* USE_PROFILING_RET_TIME macro disable interrupts but we need them while waiting to end of gpu command list. So
   * re-enable them here.
   */
  __enable_irq();

  GPU_Resize_subrect_fit(src->data, dst->data, src->w, src->h, dst->w, dst->h, roi->x, roi->y, roi->w, roi->h,
                         nema_format, nema_filter_mode);

  return stm32ipl_err_Ok;
}

static void NEMA_Init()
{
  static int is_init = 0;

  if (is_init)
  {
    return ;
  }

  printf("init nema\n");
  nema_init();
  assert(!nema_get_error());
  nema_ext_hold_enable(2);
  nema_ext_hold_irq_enable(2);
  nema_ext_hold_enable(3);
  nema_ext_hold_irq_enable(3);
  printf("init nema DONE %s\n", nema_get_sw_device_name());

  cl = nema_cl_create_sized(8 * 1024);
  nema_cl_bind_circular(&cl);

  is_init = 1;
}

void resize_gpu(void)
{
  uint16_t numImages = sizeof(images) / sizeof(images[0]);
  const float xScale = 0.5f;
  const float yScale = 0.5f;
  uint32_t screenHeight;
  uint32_t screenWidth;

  NEMA_Init();

  BSP_LCD_GETXSIZE(0, &screenWidth);
  BSP_LCD_GETYSIZE(0, &screenHeight);

  assert(numImages > 0 &&
         images[0] != NULL &&
         images[0]->img.w > 0 &&
         images[0]->img.h > 0 &&
         images[0]->img.data != NULL);

  for (uint16_t i = 0; i < numImages; i++)
  {
    const image_t *srcImg = &images[i]->img;
    const image_t *resize_src;
    const char* imgName;
    image_t img_rgb565;
    stm32ipl_err_t ret;
    uint32_t hOffset;
    uint32_t vOffset;
    rectangle_t roi;
    image_t dstImg;

    imgName = images[i]->name;
    hOffset = (screenWidth - 2 * srcImg->w) / 3;
    vOffset = (screenHeight - srcImg->h) / 2;
    roi.x = srcImg->w / 4;
    roi.y = srcImg->h / 4;
    roi.w = 100;
    roi.h = 100;

    ShowDemoTitle("Image GPU Resize Example");

    DrawScreen_DMA2D(srcImg, hOffset, vOffset);
    UTIL_LCD_DISPLAYSTRINGAT(hOffset, vOffset + srcImg->h, (uint8_t*)ORIGINAL_TEXT, LEFT_MODE);
    DrawRect(roi.x + hOffset, roi.y + vOffset, roi.w, roi.h, UTIL_LCD_COLOR_RED);

    if (srcImg->bpp == IMAGE_BPP_GRAYSCALE || srcImg->bpp == IMAGE_BPP_RGB565)
    {
      resize_src = srcImg;
    }
    else if (srcImg->bpp == IMAGE_BPP_RGB888)
    {
      /* Convert source image to rgb565 */
      assert(STM32Ipl_AllocData(&img_rgb565, srcImg->w, srcImg->h, IMAGE_BPP_RGB565) == stm32ipl_err_Ok);
      assert(STM32Ipl_Convert(srcImg, &img_rgb565) == stm32ipl_err_Ok);

      resize_src = &img_rgb565;
    }
    else
    {
      assert(0);
    }

    /* Allocate destination image */
    assert(STM32Ipl_AllocData(&dstImg,
                            (uint32_t)(srcImg->w * xScale),
                            (uint32_t)(srcImg->h * yScale),
                            resize_src->bpp) == stm32ipl_err_Ok);

    /* bilinear resize */
    USE_PROFILING_RET(imgName, ret, *srcImg, GPU_Resize_roi(resize_src, &roi, &dstImg, RESIZE_BILINEAR));
    if (stm32ipl_err_Ok != ret)
    {
      while(1);
    }
    DrawScreen_DMA2D(&dstImg, hOffset + srcImg->w + hOffset + dstImg.w, vOffset);
    UTIL_LCD_DISPLAYSTRINGAT(hOffset + srcImg->w + hOffset + dstImg.w, vOffset + dstImg.h, (uint8_t*)"Bilinear", LEFT_MODE);

    /* nearest resize */
    USE_PROFILING_RET(imgName, ret, *srcImg, GPU_Resize_roi(resize_src, &roi, &dstImg, RESIZE_NEAREST));
    if (stm32ipl_err_Ok != ret)
    {
      while(1);
    }
    DrawScreen_DMA2D(&dstImg, hOffset + srcImg->w + hOffset, vOffset);
    UTIL_LCD_DISPLAYSTRINGAT(hOffset + srcImg->w + hOffset, vOffset + dstImg.h, (uint8_t*)"Nearest", LEFT_MODE);

    /* Release all allocated memory. */
    STM32Ipl_ReleaseData(&dstImg);
    if (resize_src == &img_rgb565)
    {
      STM32Ipl_ReleaseData(&img_rgb565);
    }

    WaitForTouch();
  }
}

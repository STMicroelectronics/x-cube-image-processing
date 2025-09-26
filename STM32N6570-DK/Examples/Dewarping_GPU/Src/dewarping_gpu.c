/**
 ******************************************************************************
 * @file    dewarping_gpu.c
 * @author  GPM Application Team
 * @brief   GPU Dewarping example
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

#include "dewarping_gpu.h"

#include <assert.h>
#include <stdint.h>

#include "img_proc_common.h"
#include "stm32ipl.h"

#include "dewarping_map.h"
#include "nema_core.h"
#include "nema_error.h"

#include "img44_320x192.h"

void nema_enable_tiling(int);

#define INFO_MSG_FONT Font12

const image_item_t* images[] =
{
  &img44_320x192_item
};
static nema_cmdlist_t cl;

static int get_x_pos(const image_t *img, int column)
{
  uint32_t screenWidth;
  int hspace;

  BSP_LCD_GETXSIZE(0, &screenWidth);

  hspace = (screenWidth - img->w * 2) / 3;

  return hspace + column * (img->w + hspace);
}

static int get_y_pos(const image_t *img, int row)
{
  uint32_t screenHeight;
  uint32_t fontHeight;
  int vspace;

  BSP_LCD_GETYSIZE(0, &screenHeight);
  fontHeight = UTIL_LCD_GetFont()->Height;

  vspace = (screenHeight - 2 * fontHeight - img->h * 2) / 2;

  return fontHeight + row * (img->h + vspace);
}

static void GPU_Dewarp_rgb565_fp(uint8_t *src, uint8_t *dst, int w, int h, const uint16_t *fp, nema_tex_mode_t tex_mode)
{
  nema_bind_dst_tex((uintptr_t) dst, w, h, NEMA_RGB565, -1);
  nema_set_clip(0, 0, w, h);
  nema_enable_tiling(1);
  nema_set_blend_blit(NEMA_BL_SRC_OVER | NEMA_BLOP_LUT);
  nema_bind_tex(NEMA_TEX1, (uintptr_t) fp, w, h, NEMA_UV, -1, NEMA_FILTER_PS);
  nema_bind_tex(NEMA_TEX2, (uintptr_t) src, w, h, NEMA_RGB565, -1, tex_mode);

  nema_blit(0, 0);

  nema_cl_submit(&cl);
  nema_cl_wait(&cl);
  HAL_ICACHE_Invalidate();

  assert(!nema_get_error());
}

static stm32ipl_err_t GPU_Dewarp_rgb565_fp_nearest(const image_t *src, image_t *dst, const mapxy_t *mapxy)
{
  GPU_Dewarp_rgb565_fp(src->data, dst->data, src->w, src->h, mapxy->dense_fp, NEMA_FILTER_PS);

  return stm32ipl_err_Ok;
}

static stm32ipl_err_t GPU_Dewarp_rgb565_fp_bilinear(const image_t *src, image_t *dst, const mapxy_t *mapxy)
{
  GPU_Dewarp_rgb565_fp(src->data, dst->data, src->w, src->h, mapxy->dense_fp, NEMA_FILTER_BL);

  return stm32ipl_err_Ok;
}

static void GPU_Dewarp_rgb565_sparse(uint8_t *src, uint8_t *dst, int w, int h, const int *vertices,
                                     const float *uv, const int *tri_idx, nema_tex_mode_t tex_mode)
{
  nema_bind_dst_tex((uintptr_t) dst, w, h, NEMA_RGB565, -1);
  nema_set_clip(0, 0, w, h);
  nema_bind_src_tex((uintptr_t) src, w, h, NEMA_RGB565, -1, tex_mode);
  nema_set_blend_blit(NEMA_BL_SRC);

  while (tri_idx[0] >= 0)
  {
    nema_blit_tri_uv(
      vertices[tri_idx[0] * 2 + 0], vertices[tri_idx[0] * 2 + 1], 1,
      vertices[tri_idx[1] * 2 + 0], vertices[tri_idx[1] * 2 + 1], 1,
      vertices[tri_idx[2] * 2 + 0], vertices[tri_idx[2] * 2 + 1], 1,
      uv[tri_idx[0] * 2 + 0], uv[tri_idx[0] * 2 + 1],
      uv[tri_idx[1] * 2 + 0], uv[tri_idx[1] * 2 + 1],
      uv[tri_idx[2] * 2 + 0], uv[tri_idx[2] * 2 + 1]
    );
    tri_idx += 3;
  }

  nema_cl_submit(&cl);
  nema_cl_wait(&cl);
  HAL_ICACHE_Invalidate();

  assert(!nema_get_error());
}

static stm32ipl_err_t GPU_Dewarp_rgb565_sparse_nearest(const image_t *src, image_t *dst, const mapxy_t *mapxy)
{
  GPU_Dewarp_rgb565_sparse(src->data, dst->data, src->w, src->h, mapxy->sparse_float.vertices, mapxy->sparse_float.uv,
                           mapxy->sparse_float.tri_idx, NEMA_FILTER_PS);

  return stm32ipl_err_Ok;
}

static stm32ipl_err_t GPU_Dewarp_rgb565_sparse_bilinear(const image_t *src, image_t *dst, const mapxy_t *mapxy)
{
  GPU_Dewarp_rgb565_sparse(src->data, dst->data, src->w, src->h, mapxy->sparse_float.vertices, mapxy->sparse_float.uv,
                           mapxy->sparse_float.tri_idx, NEMA_FILTER_BL);

  return stm32ipl_err_Ok;
}

static stm32ipl_err_t GPU_Dewarp_rgb565(const image_t *src, image_t *dst, const mapxy_t *mapxy, dewarping_algo_t algo)
{
  stm32ipl_err_t ret;

  switch (mapxy->type)
  {
  case MAPXY_DENSE_FLOAT:
    ret = stm32ipl_err_NotImplemented;
    break;
  case MAPXY_DENSE_FIXED_POINT_12_4:
    ret = algo == DEWARP_NEAREST ? GPU_Dewarp_rgb565_fp_nearest(src, dst, mapxy) :
                                   GPU_Dewarp_rgb565_fp_bilinear(src, dst, mapxy);
    break;
  case MAPXY_SPARSE_FLOAT:
    ret = algo == DEWARP_NEAREST ? GPU_Dewarp_rgb565_sparse_nearest(src, dst, mapxy) :
                                   GPU_Dewarp_rgb565_sparse_bilinear(src, dst, mapxy);
    break;
  default:
    assert(0);
    ret = stm32ipl_err_NotImplemented;
  }

  return ret;
}

static stm32ipl_err_t GPU_Dewarp(const image_t *src, image_t *dst, const mapxy_t *mapxy, dewarping_algo_t algo)
{
  stm32ipl_err_t ret;

  /* USE_PROFILING_RET_TIME macro disable interrupts but we need them while waiting to end of gpu command list. So
   * re-enable them here.
   */
  __enable_irq();

  switch (src->bpp)
  {
  case IMAGE_BPP_RGB565:
    ret = GPU_Dewarp_rgb565(src, dst, mapxy, algo);
    break;
  default:
    ret = stm32ipl_err_NotImplemented;
  }

  return ret;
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

void dewarping_gpu(void)
{
  struct {
    mapxy_t mapxy;
    dewarping_algo_t algo;
    int column;
    int row;
    size_t mem_usage;
    char *legend;
  } config[] = {
    {
      .mapxy = {
        .type = MAPXY_DENSE_FIXED_POINT_12_4,
        .dense_fp = (const uint16_t *) mapxy_fp_12_4_swap
      },
      .algo = DEWARP_NEAREST,
      .column = 1,
      .row = 0,
      .mem_usage = sizeof(mapxy_fp_12_4_swap),
      .legend = "gpu dense nearest",
    },
    {
      .mapxy = {
        .type = MAPXY_DENSE_FIXED_POINT_12_4,
        .dense_fp = (const uint16_t *) mapxy_fp_12_4_swap
      },
      .algo = DEWARP_BILINEAR,
      .column = 1,
      .row = 1,
      .mem_usage = sizeof(mapxy_fp_12_4_swap),
      .legend = "gpu dense bilinear",
    },
    {
      .mapxy = {
        .type = MAPXY_SPARSE_FLOAT,
        .sparse_float = {
          .vertices = (const int *) vertices,
          .uv = (const float *) uv,
          .tri_idx = (const int *) tri_idx
        }
      },
      .algo = DEWARP_BILINEAR,
      .column = 0,
      .row = 1,
      .mem_usage = sizeof(vertices) + sizeof(uv) + sizeof(tri_idx),
      .legend = "gpu sparse bilinear",
    },
  };
  uint32_t screenWidth;
  uint32_t screenHeight;
  image_t img_rgb565;

  NEMA_Init();

  /* Get the LCD screen size for layout calculations */
  BSP_LCD_GETXSIZE(0, &screenWidth);
  BSP_LCD_GETYSIZE(0, &screenHeight);

  /* Validate the images array. */
  uint16_t numImages = sizeof(images) / sizeof(images[0]);
  assert(numImages > 0 &&
         images[0] != NULL &&
         images[0]->img.w > 0 &&
         images[0]->img.h > 0 &&
         images[0]->img.data != NULL);

  /* Iterate over each image to process. */
  for (uint16_t i = 0; i < numImages; i++)
  {
    const image_t *const_img = &images[i]->img;
    stm32ipl_err_t ret;
    image_t dst;
    float t_in_ms;
    char msg[128];
    int x;
    int y;
    int j;

    /* Check for null pointer in the image array. */
    if (images[i] == NULL)
    {
      printf("Image pointer at index %u is NULL\n", i);
      continue;
    }

    /* Validate image data. */
    if (const_img->w == 0 || const_img->h == 0 || const_img->data == NULL)
    {
      printf("Invalid image data at index %u\n", i);
      continue;
    }

    /* Show the demo title. */
    ShowDemoTitle("Image GPU Dewarping Example");

    /* Convert source image to rgb565 */
    ret = STM32Ipl_AllocData(&img_rgb565, const_img->w, const_img->h, IMAGE_BPP_RGB565);
    if (stm32ipl_err_Ok != ret)
    {
      while(1);
    }
    ret = STM32Ipl_Convert(const_img, &img_rgb565);
    if (stm32ipl_err_Ok != ret)
    {
      while(1);
    }

    /* Display original image. */
    x = get_x_pos(const_img, 0);
    y = get_y_pos(const_img, 0);
    DrawScreen_DMA2D(&img_rgb565, x, y);
    UTIL_LCD_DISPLAYSTRINGAT_WITH_FONT(x, y + const_img->h, (uint8_t*)ORIGINAL_TEXT, LEFT_MODE, &INFO_MSG_FONT);

    /* Allocate memory for the dewarped output image. */
    ret = STM32Ipl_AllocData(&dst, img_rgb565.w, img_rgb565.h, img_rgb565.bpp);
    if (stm32ipl_err_Ok != ret)
    {
      while(1);
    }

    for (j = 0; j < sizeof(config)/sizeof(config[0]); j++)
    {
      int x = get_x_pos(const_img, config[j].column);
      int y = get_y_pos(const_img, config[j].row);

      USE_PROFILING_RET_TIME(images[i]->name, ret, t_in_ms, *const_img, GPU_Dewarp(&img_rgb565, &dst, &config[j].mapxy, config[j].algo));
      if (stm32ipl_err_Ok != ret)
      {
        while(1);
      }

      /* Display the dewarped result. */
      DrawScreen_DMA2D(&dst, x, y);
      snprintf(msg, sizeof(msg), "%s / %.1f ms / %d Kb", config[j].legend, t_in_ms, config[j].mem_usage / 1024);
      UTIL_LCD_DISPLAYSTRINGAT_WITH_FONT(x, y + dst.h, (uint8_t*) msg, LEFT_MODE, &INFO_MSG_FONT);
    }

    /* Release all allocated memory. */
    STM32Ipl_ReleaseData(&img_rgb565);
    STM32Ipl_ReleaseData(&dst);

    WaitForTouch();
  }
}

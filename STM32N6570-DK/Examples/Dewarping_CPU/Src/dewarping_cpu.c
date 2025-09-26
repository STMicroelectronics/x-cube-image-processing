/**
 ******************************************************************************
 * @file    dewarping_cpu.c
 * @author  GPM Application Team
 * @brief   Dewarping example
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
#include "dewarping_cpu.h"
#include "dewarping_map.h"

#include "img44_320x192.h"

#define INFO_MSG_FONT Font12

const image_item_t* images[] =
{
  &img44_320x192_item
};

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

/**
 * @brief  Demo for image dewarping.
 *         This function demonstrates how to apply a dewarping (distortion correction)
 *         operation on images. For each image:
 *         - Allocates memory and clones the source image.
 *         - Defines a region of interest (ROI) and crops the image.
 *         - Displays the cropped original image.
 *         - Applies the dewarping transformation using a predefined map.
 *         - Displays the dewarped result.
 *         - Releases all allocated memory.
 */
void dewarping_cpu(void)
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
        .type = MAPXY_DENSE_FLOAT,
        .dense_float = (const float *) mapxy_float
      },
      .algo = DEWARP_NEAREST,
      .column = 1,
      .row = 0,
      .mem_usage = sizeof(mapxy_float),
      .legend = "dense nearest",
    },
    {
      .mapxy = {
        .type = MAPXY_DENSE_FLOAT,
        .dense_float = (const float *) mapxy_float
      },
      .algo = DEWARP_BILINEAR,
      .column = 1,
      .row = 1,
      .mem_usage = sizeof(mapxy_float),
      .legend = "dense bilinear",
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
      .legend = "sparse bilinear",
    },
  };
  uint32_t screenWidth;
  uint32_t screenHeight;

  /* Get the LCD screen size for layout calculations. */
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
    float t_in_ms;
    char msg[128];
    image_t dst;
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
    ShowDemoTitle("Image Dewarping Example");

    /* Display original image. */
    x = get_x_pos(const_img, 0);
    y = get_y_pos(const_img, 0);
    DrawScreen_DMA2D(const_img, x, y);
    UTIL_LCD_DISPLAYSTRINGAT_WITH_FONT(x, y + const_img->h, (uint8_t*)ORIGINAL_TEXT, LEFT_MODE, &INFO_MSG_FONT);

    /* Allocate memory for the dewarped output image. */
    ret = STM32Ipl_AllocData(&dst, const_img->w, const_img->h, const_img->bpp);
    if (stm32ipl_err_Ok != ret)
    {
      ShowError("Error: out of memory.");
      assert(0);
    }

    for (j = 0; j < 3; j++)
    {
      int x = get_x_pos(const_img, config[j].column);
      int y = get_y_pos(const_img, config[j].row);

      /* Apply the dewarping transformation. */
      USE_PROFILING_RET_TIME(images[i]->name, ret, t_in_ms, *const_img, STM32Ipl_Dewarp(const_img, &dst, &config[j].mapxy, config[j].algo));
      if (stm32ipl_err_Ok != ret)
      {
        ShowError("Dewarp error");
        break;
      }

      /* Display the dewarped result. */
      DrawScreen_DMA2D(&dst, x, y);
      snprintf(msg, sizeof(msg), "%s / %.1f ms / %d Kb", config[j].legend, t_in_ms, config[j].mem_usage / 1024);
      UTIL_LCD_DISPLAYSTRINGAT_WITH_FONT(x, y + dst.h, (uint8_t*) msg, LEFT_MODE, &INFO_MSG_FONT);
    }

    /* Release all allocated memory. */
    STM32Ipl_ReleaseData(&dst);

    WaitForTouch();
  }
}

/**
 ******************************************************************************
 * @file    draw_polygon.c
 * @author  GPM Application Team
 * @brief   Draw polygon example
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
#include "draw_polygon.h"

#include  "img020_320x192_24.h"   /* Bee. */
#include  "img020_320x192_16.h"   /* Bee. */
#include  "img020_320x192_04.h"   /* Bee. */
#include  "img010_320x192_08_asc.h" /* Coral. */
#include  "img010_320x192_08_bin.h" /* Coral. */
#include  "img030_320x192_24_asc.h" /* Balls. */
#include  "img030_320x192_24_bin.h" /* Balls. */
#include  "img040_320x192_08.h"   /* Parrot. */
#include  "img070_320x192_08_gra.h" /* Chess. */

const image_item_t* images[] =
{
  &img020_320x192_24_item,
  &img020_320x192_16_item,
  &img020_320x192_04_item,
  &img010_320x192_08_asc_item,
  &img010_320x192_08_bin_item,
  &img030_320x192_24_asc_item,
  &img030_320x192_24_bin_item,
  &img040_320x192_08_item,
  &img070_320x192_08_gra_item,
};

/* static function prototype */
static stm32ipl_err_t draw_polygon_with_profiling(image_t* img, const point_t* points, size_t count,
                                                  stm32ipl_color_t color, uint16_t thickness,
                                                  const char *imgName);


/**
  * @brief  Draws various polygons (rectangle, quadrilateral, triangle) on a set of images.
  *         For each image in the global `images` array, this function:
  *           - displays the demo title,
  *           - draws a red rectangle, green quadrilateral, and blue triangle with specified thickness,
  *           - renders the modified image centered on the screen,
  *           - displays the image name below the image,
  *           - waits for user touch input before proceeding to the next image.
  *
  * @retval int Returns 0 on success, 1 on failure.
  */
void draw_polygon(void)
{
  uint32_t screenWidth = 0;
  uint32_t screenHeight = 0;
  uint16_t numImages = sizeof(images) / sizeof(images[0]);


  BSP_LCD_GETXSIZE(0, &screenWidth);
  BSP_LCD_GETYSIZE(0, &screenHeight);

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

    ShowDemoTitle("Draw Polygon Example");

    /* Make a local copy of the image to modify */
    image_t img = *const_img;

    /* Get image name */
    const char* imgName = images[i]->name ? images[i]->name : "Unnamed";

    /* Define polygons */
    const point_t rectangle[] = { {10, 11}, {100, 11}, {100, 99}, {10, 99}, {10, 11} };
    const stm32ipl_color_t rectangleColor = STM32IPL_COLOR_RED;
    const uint16_t rectangleThickness = 5;

    const point_t quadrilateral[] = { {120, 20}, {200, 30}, {180, 100}, {110, 100}, {120, 20} };
    const stm32ipl_color_t quadrilateralColor = STM32IPL_COLOR_GREEN;
    const uint16_t quadrilateralThickness = 2;

    const point_t triangle[] = { {250, 19}, {300, 147}, {200, 147}, {250, 19} };
    const stm32ipl_color_t triangleColor = STM32IPL_COLOR_BLUE;
    const uint16_t triangleThickness = 1;

    /* Draw polygons with profiling and error checking */
    if (draw_polygon_with_profiling(&img, rectangle, sizeof(rectangle) / sizeof(point_t), rectangleColor, rectangleThickness, imgName) != stm32ipl_err_Ok)
    {
      printf("Failed to draw rectangle on image %s\n", imgName);
    }

    if (draw_polygon_with_profiling(&img, quadrilateral, sizeof(quadrilateral) / sizeof(point_t), quadrilateralColor, quadrilateralThickness, imgName) != stm32ipl_err_Ok)
    {
      printf("Failed to draw quadrilateral on image %s\n", imgName);
    }

    if (draw_polygon_with_profiling(&img, triangle, sizeof(triangle) / sizeof(point_t), triangleColor, triangleThickness, imgName) != stm32ipl_err_Ok)
    {
      printf("Failed to draw triangle on image %s\n", imgName);
    }


    /* Display the image centered on screen */
    DrawScreen_DMA2D(&img, (screenWidth - img.w) / 2, (screenHeight - img.h) / 2);

    /* Display image name below the image */
    UTIL_LCD_DISPLAYSTRINGAT((screenWidth - img.w) / 2, ((screenHeight - img.h) / 2) + img.h, (uint8_t*)imgName, LEFT_MODE);

    /* Wait for user touch input */
    WaitForTouch();
  }

}

/**
  * @brief  Helper function to draw a polygon on an image with profiling and error checking.
  * @param  img Pointer to the image to draw on.
  * @param  points Array of points defining the polygon.
  * @param  count Number of points in the polygon.
  * @param  color Color to use for drawing.
  * @param  thickness Thickness of the polygon lines.
  * @param  imgName Pointer to the image name
  * @retval stm32ipl_err_t Error code from drawing function.
  */
static stm32ipl_err_t draw_polygon_with_profiling(image_t* img, const point_t* points, size_t count,
                                                  stm32ipl_color_t color, uint16_t thickness,
                                                  const char *imgName)
{
  if (img == NULL || points == NULL || count == 0 || imgName == NULL)
  {
    printf("Invalid parameters to draw_polygon_with_profiling\n");
    return stm32ipl_err_InvalidParameter;
  }

  stm32ipl_err_t ret;
  USE_PROFILING_RET(imgName, ret, *img,
    STM32Ipl_DrawPolygon(img, points, count, color, thickness));
  if (ret != stm32ipl_err_Ok)
  {
    printf("Cannot draw polygon (error code: %d)\n", ret);
  }
  return ret;
}

/**
 ******************************************************************************
 * @file    logical_operators.c
 * @author  GPM Application Team
 * @brief   logical operators example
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
#include "logical_operators.h"

#include "img10_100x100_24.h"   /* Circle A. */
#include "img11_100x100_24.h"   /* Circle B (A + displacement) */
#include "img12_100x100_08.h"   /* Circle A. */
#include "img13_100x100_08.h"   /* Circle B (A + displacement) */

const image_item_t* images[] =
{
  &img10_100x100_24_item,
  &img11_100x100_24_item,
  &img12_100x100_08_item,
  &img13_100x100_08_item,
};

/**
 * @brief  Function pointer type for logical image operations.
 * @param  dst Destination image.
 * @param  src Source image (may be NULL for unary ops).
 * @retval stm32ipl_err_t Error code.
 */
typedef stm32ipl_err_t (*logic_op_func_t)(image_t *dst, const image_t *src);

/**
 * @brief  Structure describing a logical operation for the demo.
 */
typedef struct
{
  const char      *label;         /**< Label to display under the image. */
  const char      *op_func_name;  /**< Label to display under the image. */
  logic_op_func_t  op_func;       /**< Function pointer to the operation. */
  const image_t   *src;           /**< Source image for binary ops, NULL for unary. */
  uint32_t         x;             /**< X position for drawing. */
  uint32_t         y;             /**< Y position for drawing. */
} logic_op_desc_t;


/* Static function prototypes */
static stm32ipl_err_t op_invert(image_t *dst, const image_t *src);
static stm32ipl_err_t op_and(image_t *dst, const image_t *src);
static stm32ipl_err_t op_or(image_t *dst, const image_t *src);
static stm32ipl_err_t op_xor(image_t *dst, const image_t *src);
static stm32ipl_err_t op_nand(image_t *dst, const image_t *src);
static stm32ipl_err_t op_nor(image_t *dst, const image_t *src);
static stm32ipl_err_t op_xnor(image_t *dst, const image_t *src);
static stm32ipl_err_t op_diff(image_t *dst, const image_t *src);
static void perform_logic_op(const logic_op_desc_t *op, const image_t *imgA, const image_t *imgB, image_t *auxImg, const char *imgName);

/**
* @brief  Demo for logical operators on images.
*         This function demonstrates the use of various logical operations
*         (invert, and, or, xor, nand, nor, xnor, diff) on pairs of images.
*         For each image pair, it allocates memory, clones the images,
*         displays the originals, applies each logical operation, displays
*         the results, and then releases resources.
*/
void logical_operators(void)
{
  uint32_t screenWidth;
  uint32_t screenHeight;
  char msg[256];
  image_t imgA;
  image_t imgB;
  image_t auxImg = {0};

  BSP_LCD_GETXSIZE(0, &screenWidth);
  BSP_LCD_GETYSIZE(0, &screenHeight);

  uint16_t numImages = sizeof(images) / sizeof(images[0]);
  assert(numImages > 0 &&
         images[0] != NULL &&
         images[0]->img.w > 0 &&
         images[0]->img.h > 0 &&
         images[0]->img.data != NULL);

  for (uint16_t i = 0; i < numImages; i += 2)
  {
    if (images[i] == NULL)
    {
      printf("Image pointer at index %u is NULL\n", i);
      continue;
    }

    const image_t* const_imgA = &images[i]->img;
    const image_t* const_imgB = &images[i+1]->img;
    if (const_imgA->w == 0 || const_imgA->h == 0 || const_imgA->data == NULL)
    {
      printf("Invalid image data at index %u\n", i);
      continue;
    }

    if (STM32Ipl_AllocData(&imgA, const_imgA->w, const_imgA->h, (image_bpp_t) const_imgA->bpp) != stm32ipl_err_Ok)
    {
      ShowError("Error: out of memory.");
      assert(0);
    }
    if (STM32Ipl_AllocData(&imgB, const_imgB->w, const_imgB->h, (image_bpp_t) const_imgB->bpp) != stm32ipl_err_Ok)
    {
      ShowError("Error: out of memory.");
      assert(0);
    }
    if ((stm32ipl_err_Ok == STM32Ipl_Clone(const_imgA, &imgA)) &&
        (stm32ipl_err_Ok == STM32Ipl_Clone(const_imgB, &imgB)))
    {
      ShowDemoTitle("Image Logical Operators Example");

      uint32_t hOffset = (screenWidth - 4 * imgA.w) / 5;
      uint32_t vOffset = (screenHeight - 3 * imgA.h) / 4;

      uint32_t x1 = hOffset;
      uint32_t x2 = x1 + imgA.w + hOffset;
      uint32_t x3 = x2 + imgA.w + hOffset;
      uint32_t x4 = x3 + imgA.w + hOffset;

      uint32_t y1 = vOffset;
      uint32_t y2 = y1 + imgA.h + vOffset;
      uint32_t y3 = y2 + imgA.h + vOffset;

      /* Show imageA.*/
      DrawScreen_DMA2D(&imgA, x1, y1);
      UTIL_LCD_DISPLAYSTRINGAT(x1, y1 + imgA.w, (uint8_t *)"a", LEFT_MODE);

      /* Show imageB.*/
      DrawScreen_DMA2D(&imgB, x2, y1);
      UTIL_LCD_DISPLAYSTRINGAT(x2, y1 + imgA.w, (uint8_t *)"b", LEFT_MODE);

      if (stm32ipl_err_Ok == STM32Ipl_Clone(&imgB, &auxImg))
      {
        /* Define all operations to perform and display */
        logic_op_desc_t ops[] =
        {
          { "~b",      "STM32Ipl_Invert", op_invert,  &imgB, x3, y1 },
          { "a & b",   "STM32Ipl_And",    op_and,     &imgB, x1, y2 },
          { "a | b",   "STM32Ipl_Or",     op_or,      &imgB, x2, y2 },
          { "a ^ b",   "STM32Ipl_Xor",    op_xor,     &imgB, x3, y2 },
          { "a & ~b",  "STM32Ipl_Nand",   op_nand,    &imgB, x1, y3 },
          { "a | ~b",  "STM32Ipl_Nor",    op_nor,     &imgB, x2, y3 },
          { "a ^ ~b",  "STM32Ipl_Xnor",   op_xnor,    &imgB, x3, y3 },
          { "a SUB b", "STM32Ipl_Diff",   op_diff,    NULL,  x4, y2 }
        };

        for (size_t opi = 0; opi < sizeof(ops)/sizeof(ops[0]); ++opi)
        {
          perform_logic_op(&ops[opi], &imgA, &imgB, &auxImg, images[i]->name);
        }

        STM32Ipl_ReleaseData(&auxImg);
      }
      else
      {
        ShowError("Error: out of memory.");
      }

      STM32Ipl_ReleaseData(&imgA);
      STM32Ipl_ReleaseData(&imgB);
    }
    else
    {
      if (!imgA.data && !imgB.data)
        sprintf(msg, "Error reading %s and %s", images[i]->name, images[i+1]->name);
      else if (!imgA.data && imgB.data)
      {
        sprintf(msg, "Error reading %s", images[i]->name);
        STM32Ipl_ReleaseData(&imgB);
      }
      else if (imgA.data && !imgB.data)
      {
        sprintf(msg, "Error reading %s", images[i + 1]->name);
        STM32Ipl_ReleaseData(&imgA);
      }
      ShowError(msg);
    }

    WaitForTouch();
  }
}


/* Logical operation wrappers */
static stm32ipl_err_t op_invert(image_t *dst, const image_t *src)
{
  (void)src;
  return STM32Ipl_Invert(dst);
}
static stm32ipl_err_t op_and(image_t *dst, const image_t *src)
{
  return STM32Ipl_And(dst, src, 0, NULL);
}
static stm32ipl_err_t op_or(image_t *dst, const image_t *src)
{
  return STM32Ipl_Or(dst, src, 0, NULL);
}
static stm32ipl_err_t op_xor(image_t *dst, const image_t *src)
{
  return STM32Ipl_Xor(dst, src, 0, NULL);
}
static stm32ipl_err_t op_nand(image_t *dst, const image_t *src)
{
  return STM32Ipl_Nand(dst, src, 0, NULL);
}
static stm32ipl_err_t op_nor(image_t *dst, const image_t *src)
{
  return STM32Ipl_Nor(dst, src, 0, NULL);
}
static stm32ipl_err_t op_xnor(image_t *dst, const image_t *src)
{
  return STM32Ipl_Xnor(dst, src, 0, NULL);
}
static stm32ipl_err_t op_diff(image_t *dst, const image_t *src)
{
  (void)src;
  return STM32Ipl_Diff(dst, NULL, 200, NULL);
}

/**
 * @brief  Perform and display a logical operation.
 * @param  op Operation descriptor.
 * @param  imgA First image.
 * @param  imgB Second image.
 * @param  auxImg Auxiliary image buffer.
 * @param  imgName Name for profiling.
 */
static void perform_logic_op(const logic_op_desc_t *op, const image_t *imgA, const image_t *imgB, image_t *auxImg, const char *imgName)
{
  STM32Ipl_CopyData(imgA, auxImg);
  USE_PROFILING_EXT(op->op_func_name, imgName, *auxImg,\
    op->op_func(auxImg, op->src ? imgB : NULL);
  );
  DrawScreen_DMA2D(auxImg, op->x, op->y);
  UTIL_LCD_DISPLAYSTRINGAT(op->x, op->y + imgA->h, (uint8_t *)op->label, LEFT_MODE);
}

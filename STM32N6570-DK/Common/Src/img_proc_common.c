/**
 ******************************************************************************
 * @file    img_proc_common.c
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

#include <stdio.h>
#include <assert.h>
#include <stdint.h>

#include "img_proc_common.h"


/* 256-level grayscale color lookup table (ARGB8888) */
ALIGN_32BYTES(static const uint32_t l8Clut[256]) = {
  0x000000, 0x010101, 0x020202, 0x030303, 0x040404, 0x050505, 0x060606, 0x070707,
  0x080808, 0x090909, 0x0a0a0a, 0x0b0b0b, 0x0c0c0c, 0x0d0d0d, 0x0e0e0e, 0x0f0f0f,
  0x101010, 0x111111, 0x121212, 0x131313, 0x141414, 0x151515, 0x161616, 0x171717,
  0x181818, 0x191919, 0x1a1a1a, 0x1b1b1b, 0x1c1c1c, 0x1d1d1d, 0x1e1e1e, 0x1f1f1f,
  0x202020, 0x212121, 0x222222, 0x232323, 0x242424, 0x252525, 0x262626, 0x272727,
  0x282828, 0x292929, 0x2a2a2a, 0x2b2b2b, 0x2c2c2c, 0x2d2d2d, 0x2e2e2e, 0x2f2f2f,
  0x303030, 0x313131, 0x323232, 0x333333, 0x343434, 0x353535, 0x363636, 0x373737,
  0x383838, 0x393939, 0x3a3a3a, 0x3b3b3b, 0x3c3c3c, 0x3d3d3d, 0x3e3e3e, 0x3f3f3f,
  0x404040, 0x414141, 0x424242, 0x434343, 0x444444, 0x454545, 0x464646, 0x474747,
  0x484848, 0x494949, 0x4a4a4a, 0x4b4b4b, 0x4c4c4c, 0x4d4d4d, 0x4e4e4e, 0x4f4f4f,
  0x505050, 0x515151, 0x525252, 0x535353, 0x545454, 0x555555, 0x565656, 0x575757,
  0x585858, 0x595959, 0x5a5a5a, 0x5b5b5b, 0x5c5c5c, 0x5d5d5d, 0x5e5e5e, 0x5f5f5f,
  0x606060, 0x616161, 0x626262, 0x636363, 0x646464, 0x656565, 0x666666, 0x676767,
  0x686868, 0x696969, 0x6a6a6a, 0x6b6b6b, 0x6c6c6c, 0x6d6d6d, 0x6e6e6e, 0x6f6f6f,
  0x707070, 0x717171, 0x727272, 0x737373, 0x747474, 0x757575, 0x767676, 0x777777,
  0x787878, 0x797979, 0x7a7a7a, 0x7b7b7b, 0x7c7c7c, 0x7d7d7d, 0x7e7e7e, 0x7f7f7f,
  0x808080, 0x818181, 0x828282, 0x838383, 0x848484, 0x858585, 0x868686, 0x878787,
  0x888888, 0x898989, 0x8a8a8a, 0x8b8b8b, 0x8c8c8c, 0x8d8d8d, 0x8e8e8e, 0x8f8f8f,
  0x909090, 0x919191, 0x929292, 0x939393, 0x949494, 0x959595, 0x969696, 0x979797,
  0x989898, 0x999999, 0x9a9a9a, 0x9b9b9b, 0x9c9c9c, 0x9d9d9d, 0x9e9e9e, 0x9f9f9f,
  0xa0a0a0, 0xa1a1a1, 0xa2a2a2, 0xa3a3a3, 0xa4a4a4, 0xa5a5a5, 0xa6a6a6, 0xa7a7a7,
  0xa8a8a8, 0xa9a9a9, 0xaaaaaa, 0xababab, 0xacacac, 0xadadad, 0xaeaeae, 0xafafaf,
  0xb0b0b0, 0xb1b1b1, 0xb2b2b2, 0xb3b3b3, 0xb4b4b4, 0xb5b5b5, 0xb6b6b6, 0xb7b7b7,
  0xb8b8b8, 0xb9b9b9, 0xbababa, 0xbbbbbb, 0xbcbcbc, 0xbdbdbd, 0xbebebe, 0xbfbfbf,
  0xc0c0c0, 0xc1c1c1, 0xc2c2c2, 0xc3c3c3, 0xc4c4c4, 0xc5c5c5, 0xc6c6c6, 0xc7c7c7,
  0xc8c8c8, 0xc9c9c9, 0xcacaca, 0xcbcbcb, 0xcccccc, 0xcdcdcd, 0xcecece, 0xcfcfcf,
  0xd0d0d0, 0xd1d1d1, 0xd2d2d2, 0xd3d3d3, 0xd4d4d4, 0xd5d5d5, 0xd6d6d6, 0xd7d7d7,
  0xd8d8d8, 0xd9d9d9, 0xdadada, 0xdbdbdb, 0xdcdcdc, 0xdddddd, 0xdedede, 0xdfdfdf,
  0xe0e0e0, 0xe1e1e1, 0xe2e2e2, 0xe3e3e3, 0xe4e4e4, 0xe5e5e5, 0xe6e6e6, 0xe7e7e7,
  0xe8e8e8, 0xe9e9e9, 0xeaeaea, 0xebebeb, 0xececec, 0xededed, 0xeeeeee, 0xefefef,
  0xf0f0f0, 0xf1f1f1, 0xf2f2f2, 0xf3f3f3, 0xf4f4f4, 0xf5f5f5, 0xf6f6f6, 0xf7f7f7,
  0xf8f8f8, 0xf9f9f9, 0xfafafa, 0xfbfbfb, 0xfcfcfc, 0xfdfdfd, 0xfefefe, 0xffffff
};


/**
 * @brief Returns the DMA2D input color mode corresponding to the image pixel format.
 * @param format Image pixel format (e.g. IMAGE_BPP_BINARY, IMAGE_BPP_GRAYSCALE, etc.).
 * @return DMA2D input color mode constant or 0xFFFFFFFE if unsupported.
 */
static uint32_t getInputColorMode(uint32_t format)
{
  switch (format)
  {
    case IMAGE_BPP_BINARY:
      /* Binary format not directly supported, use L8 with conversion */
      return DMA2D_INPUT_L8;

    case IMAGE_BPP_GRAYSCALE:
      return DMA2D_INPUT_L8;

    case IMAGE_BPP_RGB565:
      return DMA2D_INPUT_RGB565;

    case IMAGE_BPP_RGB888:
      return DMA2D_INPUT_RGB888;

    default:
      return 0xFFFFFFFE; /* Unsupported format */
  }
}


/**
 * @brief Draws an image on the screen at specified coordinates using DMA2D hardware acceleration.
 * Supported formats: Binary, Grayscale, RGB565, RGB888.
 * @param img Pointer to the image structure containing image data and metadata.
 * @param x   X coordinate on the screen (top-left corner).
 * @param y   Y coordinate on the screen (top-left corner).
 */
void DrawScreen_DMA2D(const image_t *img, uint16_t x, uint16_t y)
{
#ifndef DISABLE_DISPLAY
  static DMA2D_HandleTypeDef hlcd_dma2d;
  uint32_t inputLineOffset = 0;
  uint32_t cssMode = DMA2D_NO_CSS;
  uint32_t saveBytesSwap;
  uint32_t bytesSwap = DMA2D_BYTES_REGULAR;

  /* Validate input parameters */
  if (!img || !img->data)
  {
    /* TODO: Handle invalid parameter error properly (e.g. log error, assert, etc.) */
    while (1);
  }

  /* Clean data cache to ensure data coherency */
  SCB_CleanDCache();

  /* Save current BytesSwap setting */
  saveBytesSwap = hlcd_dma2d.Init.BytesSwap;

  /* Calculate destination address in framebuffer (ARGB8888, 4 bytes per pixel) */
  uint32_t destination = (uint32_t)lcd_bg_buffer + (y * LCD_DEFAULT_WIDTH + x) * 4;
  uint32_t source = (uint32_t)img->data;

  /* Configure DMA2D parameters */
  hlcd_dma2d.Init.Mode           = DMA2D_M2M_PFC;
  hlcd_dma2d.Init.ColorMode      = DMA2D_OUTPUT_ARGB8888;
  hlcd_dma2d.Init.OutputOffset   = LCD_DEFAULT_WIDTH - img->w;
  hlcd_dma2d.Init.AlphaInverted  = DMA2D_REGULAR_ALPHA;
  hlcd_dma2d.Init.RedBlueSwap    = DMA2D_RB_REGULAR;
  hlcd_dma2d.Init.BytesSwap      = bytesSwap;
  hlcd_dma2d.Init.LineOffsetMode = DMA2D_LOM_PIXELS;

  hlcd_dma2d.XferCpltCallback    = NULL;
  hlcd_dma2d.XferErrorCallback   = NULL;

  /* Configure DMA2D foreground layer */
  hlcd_dma2d.LayerCfg[DMA2D_FOREGROUND_LAYER].AlphaMode         = DMA2D_REPLACE_ALPHA;
  hlcd_dma2d.LayerCfg[DMA2D_FOREGROUND_LAYER].InputAlpha        = 0xFF;
  hlcd_dma2d.LayerCfg[DMA2D_FOREGROUND_LAYER].InputColorMode    = getInputColorMode(img->bpp);
  hlcd_dma2d.LayerCfg[DMA2D_FOREGROUND_LAYER].InputOffset       = inputLineOffset;
  hlcd_dma2d.LayerCfg[DMA2D_FOREGROUND_LAYER].AlphaInverted     = DMA2D_REGULAR_ALPHA;
  hlcd_dma2d.LayerCfg[DMA2D_FOREGROUND_LAYER].RedBlueSwap       = DMA2D_RB_REGULAR;
  hlcd_dma2d.LayerCfg[DMA2D_FOREGROUND_LAYER].ChromaSubSampling = cssMode;

  hlcd_dma2d.Instance = DMA2D;

  /* Initialize DMA2D */
  if (HAL_DMA2D_DeInit(&hlcd_dma2d) != HAL_OK)
  {
    /* TODO: Handle deinit error */
    return;
  }

  if (HAL_DMA2D_Init(&hlcd_dma2d) != HAL_OK)
  {
    /* TODO: Handle init error */
    return;
  }

  if (HAL_DMA2D_ConfigLayer(&hlcd_dma2d, DMA2D_FOREGROUND_LAYER) != HAL_OK)
  {
    /* TODO: Handle layer config error */
    return;
  }

  /* Load color lookup table (CLUT) for grayscale or binary images */
  if (img->bpp == IMAGE_BPP_GRAYSCALE || img->bpp == IMAGE_BPP_BINARY)
  {
    DMA2D_CLUTCfgTypeDef CLUTCfg;

    CLUTCfg.CLUTColorMode = DMA2D_CCM_ARGB8888;
    CLUTCfg.pCLUT         = (uint32_t*)l8Clut;
    CLUTCfg.Size          = 255;

    if (HAL_DMA2D_CLUTStartLoad(&hlcd_dma2d, &CLUTCfg, DMA2D_FOREGROUND_LAYER) != HAL_OK)
    {
      /* TODO: Handle CLUT load error */
      return;
    }

    HAL_DMA2D_PollForTransfer(&hlcd_dma2d, 30);
  }


  if (img->bpp == IMAGE_BPP_BINARY)
  {
    /* Binary format is not supported, so a conversion to L8 is needed. */
    source = (uint32_t)malloc(img->w * img->h);
    if (source)
    {
      uint8_t *ptr = (uint8_t*)source;
      for (int32_t i = 0; i < img->h; i++)
      {
        uint32_t *row = IMAGE_COMPUTE_BINARY_PIXEL_ROW_PTR((image_t*)img, i);
        for (int32_t j = 0; j < img->w; j++)
        {
          *ptr++ = (IMAGE_GET_BINARY_PIXEL_FAST(row, j) ? 0xFF : 0);
        }
      }
    }
    else
    {
      /* TODO: Handle out of memory error */
      assert(0);
    }
    SCB_CleanDCache_by_Addr((uint32_t*)source, img->w * img->h);
  }


  /* Start DMA2D transfer from source image to framebuffer */
  if (HAL_DMA2D_Start(&hlcd_dma2d, source, destination, img->w, img->h) == HAL_OK)
  {
    HAL_DMA2D_PollForTransfer(&hlcd_dma2d, 30);
  }
  else
  {
    /* TODO: Handle DMA2D start error */
  }


  if (img->bpp == IMAGE_BPP_BINARY)
  {
    free((void*)source);
  }


  /* Restore previous BytesSwap setting */
  hlcd_dma2d.Init.BytesSwap = saveBytesSwap;

#else
  (void)img;
  (void)x;
  (void)y;
#endif
}



/**
 * @brief Displays the demo title on the LCD screen.
 * @param name Pointer to the null-terminated string containing the title.
 */
void ShowDemoTitle(const char *name)
{
#ifndef DISABLE_DISPLAY
  UTIL_LCD_ClearStringLine(TITLE_LINE);

  UTIL_LCD_SetTextColor(TITLE_COLOUR);
  UTIL_LCD_DisplayStringAt(0, LINE(TITLE_LINE), (uint8_t*)name, CENTER_MODE);
  UTIL_LCD_SetTextColor(DEFAULT_COLOUR);

//  ShowSTLogoSmall(730, 416);
#else
  (void) name;
#endif
}



/**
 * @brief Displays a hint text on the LCD screen.
 * @param text Pointer to the null-terminated string containing the hint.
 */
void ShowHintA(const char *text)
{
#ifndef DISABLE_DISPLAY
  UTIL_LCD_SetTextColor(HINT_COLOUR);
  UTIL_LCD_DisplayStringAt(0, LINE(HINT_A_LINE), (uint8_t*)text, CENTER_MODE);
  UTIL_LCD_SetTextColor(DEFAULT_COLOUR);
#else
  (void) text;
#endif
}


/* Show the main demo page. */
bool ShowDemoPage(const char *name)
{

  printf("\n%s\n", name);
  printf("==============================\n");

#ifndef DISABLE_DISPLAY
  TS_State_t tsState;

  UTIL_LCD_Clear(UTIL_LCD_COLOR_WHITE);

 // ShowSTLogoLarge(240, 10);

  UTIL_LCD_SetTextColor(UTIL_LCD_COLOR_DARKBLUE);

  UTIL_LCD_DisplayStringAt(0, LINE(7), (uint8_t*)"STM32 Image Processing", CENTER_MODE);
  UTIL_LCD_DisplayStringAt(0, LINE(9), (uint8_t*)name, CENTER_MODE);
  UTIL_LCD_DisplayStringAt(0, LINE(11), (uint8_t*)"Example", CENTER_MODE);

  UTIL_LCD_SetTextColor(DEFAULT_COLOUR);

  ShowHintA(TOUCH_TEXT);
//  ShowHintB(BUTTON_TEXT);

  HAL_Delay(100);

#ifndef DISABLE_INTERACTIVE
   do
   {
//    if (ButtonPressed())
//    {
//      UTIL_LCD_Clear(UTIL_LCD_COLOR_WHITE);
//      return false;
//    }

    BSP_TS_GetState(0, &tsState);
   } while (!tsState.TouchDetected);

#ifdef USE_STM32N6570_DK
  // Attempt to fix issue where touch long press is detected as touch release
  TS_Init_t hts;
  BSP_TS_DeInit(0);
  hts.Width = STM32IPL_LCD_WIDTH;
  hts.Height = STM32IPL_LCD_HEIGHT;
  hts.Orientation = TS_SWAP_XY | TS_SWAP_Y;
  hts.Accuracy = 0;
  BSP_TS_Init(0, &hts);
#endif /* End #ifdef USE_STM32N6570_DK */
  do
  {
    BSP_TS_GetState(0, &tsState);
  } while (tsState.TouchDetected);

  UTIL_LCD_Clear(UTIL_LCD_COLOR_WHITE);
#endif /* End #ifndef DISABLE_INTERACTIVE */
#endif /* End #ifndef DISABLE_DISPLAY */
  return true;
}

/**
 * @brief Displays an error message on the console and LCD screen.
 * @param text Pointer to the null-terminated string containing the error message.
 */
void ShowError(const char *text)
{
  /* Print error message to console */
  printf("ERROR: %s\n", text);

#ifndef DISABLE_DISPLAY
  /* Clear the result line on LCD */
  UTIL_LCD_ClearStringLine(RES_LINE);

  /* Display error message in error color */
  UTIL_LCD_SetTextColor(ERROR_COLOUR);
  UTIL_LCD_DisplayStringAtLine(RES_LINE, (uint8_t*)text);
  UTIL_LCD_SetTextColor(DEFAULT_COLOUR);
#endif
}


/**
 * @brief Waits until the screen is touched by the user.
 *        Displays a hint text while waiting.
 */
void WaitForTouch(void)
{
#ifndef DISABLE_DISPLAY

  /* Show touch hint */
  ShowHintA(TOUCH_TEXT);

#ifndef DISABLE_INTERACTIVE
  TS_State_t tsState = {0};

  /* Wait for touch detection */
  do
  {
    BSP_TS_GetState(0, &tsState);
  } while (!tsState.TouchDetected);

#ifdef USE_STM32N6570_DK
  /* Fix for touch long press detected as release on STM32N6570_DK */
  TS_Init_t hts;
  BSP_TS_DeInit(0);
  hts.Width = STM32IPL_LCD_WIDTH;
  hts.Height = STM32IPL_LCD_HEIGHT;
  hts.Orientation = TS_SWAP_XY | TS_SWAP_Y;
  hts.Accuracy = 0;
  BSP_TS_Init(0, &hts);
#endif

  /* Wait for touch release */
  do
  {
    BSP_TS_GetState(0, &tsState);
  } while (tsState.TouchDetected);
#endif /* DISABLE_INTERACTIVE */

  /* Clear screen after touch */
  UTIL_LCD_Clear(UTIL_LCD_COLOR_WHITE);

#endif
}


/**
 * @brief Draws a rectangle on the LCD screen with specified position, size and color.
 *        The rectangle is drawn with a fixed thickness of 4 pixels.
 * @param x      X coordinate of the top-left corner.
 * @param y      Y coordinate of the top-left corner.
 * @param width  Width of the rectangle in pixels.
 * @param height Height of the rectangle in pixels.
 * @param color  Color of the rectangle (ARGB8888 format).
 */
void DrawRect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t color)
{
#ifndef DISABLE_DISPLAY
  uint32_t th = 4; /* Thickness of rectangle border */

  /* Draw top border */
  UTIL_LCD_FillRect(x, y, width, th, color);

  /* Draw right border */
  UTIL_LCD_FillRect(x + width - th + 1, y, th, height, color);

  /* Draw bottom border */
  UTIL_LCD_FillRect(x, y + height - th + 1, width, th, color);

  /* Draw left border */
  UTIL_LCD_FillRect(x, y, th - 1, height, color);
#else
  /* Avoid unused parameter warnings */
  (void) x;
  (void) y;
  (void) width;
  (void) height;
  (void) color;
#endif
}

void UTIL_LCD_DisplayStringAtWithFont(uint32_t Xpos, uint32_t Ypos, uint8_t *Text, Text_AlignModeTypdef Mode, sFONT *font)
{
#ifndef DISABLE_DISPLAY
  sFONT *save_font = UTIL_LCD_GetFont();

  UTIL_LCD_SetFont(font);
  UTIL_LCD_DisplayStringAt(Xpos, Ypos, Text, Mode);

  UTIL_LCD_SetFont(save_font);
#else
  (void) Xpos;
  (void) Ypos;
  (void) Text;
  (void) Mode;
  (void) font;
#endif
}
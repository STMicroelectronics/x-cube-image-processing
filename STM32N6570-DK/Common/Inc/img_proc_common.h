/**
 ******************************************************************************
 * @file    img_proc_common.h
 * @author  GPM Application Team
 *
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2023 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef IMG_PROC_COMMON_H
#define IMG_PROC_COMMON_H

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "stm32ipl.h"
#include "stm32ipl_imlib.h"

#include "stm32n6570_discovery.h"
#include "stm32n6570_discovery_lcd.h"
#include "stm32n6570_discovery_ts.h"
#include "stm32_lcd.h"
#include "md5_utils.h"

/* Exported types ------------------------------------------------------------*/
typedef struct {
    const char *name;
    image_t img;
} image_item_t;

extern uint8_t lcd_bg_buffer[LCD_DEFAULT_WIDTH * LCD_DEFAULT_HEIGHT * 4];

/* Exported variables --------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported macros ------------------------------------------------------------*/
#define TITLE_LINE       0  /* Used to show the demo title. */
#define TITLE_LINE_2     1  /* Used to show the demo title. */
#define HINT_A_LINE     19  /* Used to show the first hint messages. */
#define HINT_B_LINE     18  /* Used to show the second hint messages. */

#define TITLE_COLOUR    UTIL_LCD_COLOR_BLUE     /* Used to show the demo title. */
#define HINT_COLOUR     UTIL_LCD_COLOR_LIGHTGRAY    /* Used to show the hint messages. */
#define DEFAULT_COLOUR  UTIL_LCD_COLOR_DARKBLUE /* Used to show the default messages. */
#define ERROR_COLOUR    UTIL_LCD_COLOR_RED      /* Used to show the error messages. */

#ifndef DISABLE_DISPLAY
#define BSP_LCD_GETXSIZE(instance, xsize)                                   BSP_LCD_GetXSize(instance, xsize)
#define BSP_LCD_GETYSIZE(instance, ysize)                                   BSP_LCD_GetYSize(instance, ysize)
#define UTIL_LCD_DISPLAYSTRINGAT(xpos, ypos, text, mode)                    UTIL_LCD_DisplayStringAt(xpos, ypos, text, mode)
#define UTIL_LCD_DISPLAYSTRINGAT_WITH_FONT(xpos, ypos, text, mode, font)    UTIL_LCD_DisplayStringAtWithFont(xpos, ypos, text, mode, font)
#define UTIL_LCD_DISPLAYSTRINGATLINE(line, text)                            UTIL_LCD_DisplayStringAtLine(line, text)
#define UTIL_LCD_DRAWRECT(xpos, ypos, width, height, color)                 UTIL_LCD_DrawRect(xpos, ypos, width, height, color)
#define UTIL_LCD_DRAWCIRCLE(xpos, ypos, radius, color)                      UTIL_LCD_DrawCircle(xpos, ypos, radius, color)
#else
#define BSP_LCD_GETXSIZE(instance, xsize) *xsize = 0
#define BSP_LCD_GETYSIZE(instance, ysize) *ysize = 0
#define UTIL_LCD_DISPLAYSTRINGAT(xpos, ypos, text, mode)
#define UTIL_LCD_DISPLAYSTRINGAT_WITH_FONT(xpos, ypos, text, mode, font)
#define UTIL_LCD_DISPLAYSTRINGATLINE(line, text)
#define UTIL_LCD_DRAWRECT(xpos, ypos, width, height, color)
#define UTIL_LCD_DRAWCIRCLE(xpos, ypos, radius, color)
#endif

#define STAT_LINE        2  /* Used to show the status messages. */
#define RES_LINE        17  /* Used to show the result messages. */
#define TOUCH_TEXT      "touch the display to continue"
#define ORIGINAL_TEXT   "original"
#define OUTPUT_TEXT     "output"

/* Macro to convert function call to string (function name only) */
#define EXTRACT_FUNC_NAME(func) #func
#define FUNC_NAME_ONLY(func) EXTRACT_FUNC_NAME(func)

/* Base macro for profiling execution time and printing metrics */
#define CALCULATE_METRICS(img_name, start, stop, img, func_name)           \
    do {                                                                   \
        uint32_t diff_cycles = (stop >= start) ? (stop - start)            \
                                               : (0xFFFFFFFF - start + 1) + stop; \
        float32_t elapsed_us = 1000000.0f * (diff_cycles) / HAL_RCC_GetCpuClockFreq(); \
        char md5[33]; md5_image(&(img), md5); \
        printf("Function: %s - image: %s - md5: %s - cycles: %u - duration_us: %f us\n", \
               func_name, img_name, md5, (unsigned int)diff_cycles, elapsed_us); \
    } while (0)

/* Base macro for profiling execution time and printing metrics. Allows to get elapsed time */
#define CALCULATE_METRICS_ELAPSED(img_name, start, stop, img, func_name, elapsed_var)           \
    do {                                                                   \
        uint32_t diff_cycles = (stop >= start) ? (stop - start)            \
                                               : (0xFFFFFFFF - start + 1) + stop; \
        float32_t elapsed_us = 1000000.0f * (diff_cycles) / HAL_RCC_GetCpuClockFreq(); \
        char md5[33]; md5_image(&(img), md5); \
        printf("Function: %s - image: %s - md5: %s - cycles: %u - duration_us: %f us\n", \
               func_name, img_name, md5, (unsigned int)diff_cycles, elapsed_us); \
        elapsed_var = elapsed_us / 1000; \
    } while (0)

/* Internal base macro for all profiling cases */
#define __USE_PROFILING_BASE(img_name, img, code, func_name) \
    do {                                                     \
        SCB_InvalidateICache();                              \
        SCB_CleanInvalidateDCache();                         \
        __disable_irq();                                     \
        DWT->CYCCNT = 0;                                     \
        uint32_t start = DWT->CYCCNT;                        \
        code                                                 \
        uint32_t stop = DWT->CYCCNT;                         \
        __enable_irq();                                      \
        CALCULATE_METRICS(img_name, start, stop, img, func_name); \
    } while (0)

/* Internal base macro for all profiling cases. Allows to get elapsed time */
#define __USE_PROFILING_BASE_ELAPSED(img_name, img, code, func_name, elapsed_var) \
    do {                                                     \
        SCB_InvalidateICache();                              \
        SCB_CleanInvalidateDCache();                         \
        __disable_irq();                                     \
        DWT->CYCCNT = 0;                                     \
        uint32_t start = DWT->CYCCNT;                        \
        code                                                 \
        uint32_t stop = DWT->CYCCNT;                         \
        __enable_irq();                                      \
        CALCULATE_METRICS_ELAPSED(img_name, start, stop, img, func_name, elapsed_var); \
    } while (0)

/* Profiling macro for functions without a return value */
#define USE_PROFILING(img_name, img, func) \
    __USE_PROFILING_BASE(img_name, img, func;, FUNC_NAME_ONLY(func))

/* Profiling macro for functions with a return value */
#define USE_PROFILING_RET(img_name, ret_var, img, func) \
    __USE_PROFILING_BASE(img_name, img, ret_var = func;, FUNC_NAME_ONLY(func))

/* Profiling macro for functions with a return value and elapsed time in ms */
#define USE_PROFILING_RET_TIME(img_name, ret_var, elapsed_var, img, func) \
    __USE_PROFILING_BASE_ELAPSED(img_name, img, ret_var = func;, FUNC_NAME_ONLY(func), elapsed_var)

/* Profiling macro for functions with explicit function name (for function pointers, etc.) */
#define USE_PROFILING_EXT(func_name, img_name, img, func) \
    __USE_PROFILING_BASE(img_name, img, func;, func_name)

/* Exported functions ---------------------------------------------------------*/
bool ShowDemoPage(const char *name);
void ShowDemoTitle(const char *name);
void DrawScreen_DMA2D(const image_t *img, uint16_t x, uint16_t y);
void DrawRect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t color);
void ShowError(const char *text);
void DrawScreen_DMA2D(const image_t *img, uint16_t x, uint16_t y);
void DrawRect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t color);
void WaitForTouch(void);
void UTIL_LCD_DisplayStringAtWithFont(uint32_t Xpos, uint32_t Ypos, uint8_t *Text, Text_AlignModeTypdef Mode, sFONT *font);

#endif /* IMG_PROC_COMMON_H */

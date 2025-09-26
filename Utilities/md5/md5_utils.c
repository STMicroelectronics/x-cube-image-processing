/**
 ******************************************************************************
 * @file    md5_utils.c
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

#include "md5_utils.h"

#include <assert.h>
#include <stdio.h>

#include "md5.h"

void mbedtls_platform_zeroize(void *buf, size_t len)
{
  memset(buf, 0, len);
}

void md5_image(const image_t *img, char result[33])
{
  unsigned char output[16];
  mbedtls_md5_context ctx;
  int ret;
  int i;

  mbedtls_md5_init(&ctx);

  ret = mbedtls_md5_starts_ret(&ctx);
  assert(ret == 0);

  ret = mbedtls_md5_update_ret(&ctx, img->data, STM32Ipl_ImageDataSize(img));
  assert(ret == 0);

  ret = mbedtls_md5_finish_ret(&ctx, output);
  assert(ret == 0);

  mbedtls_md5_free(&ctx);

  for (i = 0; i < 16; i++)
    sprintf(&result[2 * i], "%02x", output[i]);
  result[32] = '\0';
}

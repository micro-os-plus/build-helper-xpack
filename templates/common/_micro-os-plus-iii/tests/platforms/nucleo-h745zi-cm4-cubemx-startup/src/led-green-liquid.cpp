/*
 * DO NOT EDIT! Automatically generated from template file:
 * {{fromFilePath}}
 *
 * This file is part of the µOS++ project (https://micro-os-plus.github.io/).
 * Copyright (c) 2026 Liviu Ionescu. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose is hereby granted, under the terms of the MIT license.
 *
 * If a copy of the license was not distributed with this file, it can be
 * obtained from https://opensource.org/licenses/mit.
 */

/**
 * @file
 * @brief Definitions of the driver of the green LED of the board.
 *
 * @details
 * The driver uses the GPIO functions of the STM32 HAL.
 * The pin definitions (`LED1_PIN` and `LED1_GPIO_PORT`) are those of
 * the BSP of the board, in `stm32h7xx_nucleo.h`.
 */

// ----------------------------------------------------------------------------

#include "nucleo-h745zi-cm4-cubemx-startup/led-green.h"

// ----------------------------------------------------------------------------

// The CMSIS/HAL headers included below use C-style casts and, in the CMSIS
// core inline functions, casts that are useless in C but not in C++;
// silence both for this translation unit.
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wold-style-cast"
#pragma GCC diagnostic ignored "-Wuseless-cast"
#pragma GCC diagnostic ignored "-Wvolatile"
#endif // defined(__GNUC__)

#include <main.h>

namespace platform
{
  /**
   * @details
   * It calls `HAL_GPIO_Init()`, then `HAL_GPIO_WritePin()` with
   * `GPIO_PIN_RESET`.
   */
  void
  led_green::power_up (void)
  {
    GPIO_InitTypeDef GPIO_InitStruct = {};
    GPIO_InitStruct.Pin = LED1_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init (LED1_GPIO_PORT, &GPIO_InitStruct);

    HAL_GPIO_WritePin (LED1_GPIO_PORT, LED1_PIN, GPIO_PIN_RESET);
  }

  /**
   * @details
   * It calls `HAL_GPIO_WritePin()` with `GPIO_PIN_SET`.
   */
  void
  led_green::turn_on (void)
  {
    HAL_GPIO_WritePin (LED1_GPIO_PORT, LED1_PIN, GPIO_PIN_SET);
  }

  /**
   * @details
   * It calls `HAL_GPIO_WritePin()` with `GPIO_PIN_RESET`.
   */
  void
  led_green::turn_off (void)
  {
    HAL_GPIO_WritePin (LED1_GPIO_PORT, LED1_PIN, GPIO_PIN_RESET);
  }

  /**
   * @details
   * It calls `HAL_GPIO_TogglePin()`.
   */
  void
  led_green::toggle (void)
  {
    HAL_GPIO_TogglePin (LED1_GPIO_PORT, LED1_PIN);
  }

  /**
   * @details
   * It calls `HAL_GPIO_DeInit()`, which sets the pin in analog mode,
   * and does not disable the clock of the port.
   */
  void
  led_green::power_down (void)
  {
    HAL_GPIO_DeInit (LED1_GPIO_PORT, LED1_PIN);
  }

} // namespace platform

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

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
 * The driver uses the LED functions of the BSP of the board
 * (`stm32h5xx_nucleo.c`), for `LED_GREEN`, which is LD2.
 */

// ----------------------------------------------------------------------------

#include "nucleo-h533re-cubemx-startup/led-green.h"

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
   * It calls `BSP_LED_Init()`. The CubeMX code does not configure the
   * pin as an output: `MX_GPIO_Init()` sets PA5 in analog mode.
   */
  void
  led_green::power_up (void)
  {
    BSP_LED_Init (LED_GREEN);
  }

  /**
   * @details
   * It calls `BSP_LED_On()`.
   */
  void
  led_green::turn_on (void)
  {
    BSP_LED_On (LED_GREEN);
  }

  /**
   * @details
   * It calls `BSP_LED_Off()`.
   */
  void
  led_green::turn_off (void)
  {
    BSP_LED_Off (LED_GREEN);
  }

  /**
   * @details
   * It calls `BSP_LED_Toggle()`.
   */
  void
  led_green::toggle (void)
  {
    BSP_LED_Toggle (LED_GREEN);
  }

  /**
   * @details
   * It calls `BSP_LED_DeInit()`, which drives the pin low, then calls
   * `HAL_GPIO_DeInit()`; the clock of the port is left enabled.
   */
  void
  led_green::power_down (void)
  {
    BSP_LED_DeInit (LED_GREEN);
  }

} // namespace platform

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

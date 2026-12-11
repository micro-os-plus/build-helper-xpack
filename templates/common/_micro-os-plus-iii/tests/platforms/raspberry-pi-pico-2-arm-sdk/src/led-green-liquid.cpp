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
 * The driver uses the GPIO driver of the Pico SDK
 * (`hardware_gpio`).
 */

// ----------------------------------------------------------------------------

#include "raspberry-pi-pico-2-arm-sdk/led-green.h"

// The GPIO driver of the Pico SDK; `PICO_DEFAULT_LED_PIN` comes from the
// board header (`boards/pico2.h`), included by `pico/config_autogen.h`,
// which the SDK generates from `PICO_BOARD`.
#include <hardware/gpio.h>

// ----------------------------------------------------------------------------

namespace platform
{
  /**
   * @details
   * `gpio_init()` makes the pin an input, with the output latch low, and
   * routes it to SIO, also removing the isolation of the RP2350 pad;
   * `gpio_set_dir()` then enables the output driver, which drives the
   * pin low (the LED off).
   *
   * On the RP2350 the SDK drives the pins with the GPIO coprocessor,
   * which `os_startup_initialize_hardware()` enables before this call.
   */
  void
  led_green::power_up (void)
  {
    gpio_init (PICO_DEFAULT_LED_PIN);
    gpio_set_dir (PICO_DEFAULT_LED_PIN, GPIO_OUT);
  }

  /**
   * @details
   * The LED is active high.
   */
  void
  led_green::turn_on (void)
  {
    gpio_put (PICO_DEFAULT_LED_PIN, true);
  }

  /**
   * @details
   * The LED is active high.
   */
  void
  led_green::turn_off (void)
  {
    gpio_put (PICO_DEFAULT_LED_PIN, false);
  }

  /**
   * @details
   * The SIO XOR register changes only the bits set in the mask.
   */
  void
  led_green::toggle (void)
  {
    gpio_xor_mask (1u << PICO_DEFAULT_LED_PIN);
  }

  /**
   * @details
   * The pin returns to `GPIO_FUNC_NULL`, its reset state; as in the SDK,
   * the pad is not isolated again.
   */
  void
  led_green::power_down (void)
  {
    gpio_deinit (PICO_DEFAULT_LED_PIN);
  }
} // namespace platform

// ----------------------------------------------------------------------------

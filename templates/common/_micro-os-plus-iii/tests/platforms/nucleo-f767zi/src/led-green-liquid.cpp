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
 * The driver uses the CMSIS register structures `RCC` and `GPIOB`
 * of the device.
 */

// ----------------------------------------------------------------------------

#include "nucleo-f767zi/led-green.h"

// ----------------------------------------------------------------------------

#include <cmsis_device.h>

// ----------------------------------------------------------------------------

// The GPIOB/RCC macros below expand to C-style pointer casts (e.g.
// `((GPIO_TypeDef*) GPIOB_BASE)`); silence the resulting warning at
// each expansion site below, since `<cmsis_device.h>` only covers
// casts made while parsing stm32f7xx.h itself, not macro uses here.
#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wold-style-cast"
#endif // defined(__GNUC__)

namespace platform
{
  /**
   * @details
   * Enabling the clock of the port is harmless if another pin of the
   * port already did it. The pin is driven low through the bit
   * set/reset register (BSRR) before it is switched to output, so that
   * the LED does not flash while the output data register holds its
   * reset value; the low speed is enough for an LED.
   */
  void
  led_green::power_up (void)
  {
    RCC->AHB1ENR = RCC->AHB1ENR | RCC_AHB1ENR_GPIOBEN;

    GPIOB->BSRR = GPIO_BSRR_BR0;

    GPIOB->MODER
        = (GPIOB->MODER & ~GPIO_MODER_MODER0_Msk) | GPIO_MODER_MODER0_0;
    GPIOB->OTYPER = GPIOB->OTYPER & ~GPIO_OTYPER_OT0;
    GPIOB->OSPEEDR = GPIOB->OSPEEDR & ~GPIO_OSPEEDR_OSPEEDR0_Msk;
    GPIOB->PUPDR = GPIOB->PUPDR & ~GPIO_PUPDR_PUPDR0_Msk;
  }

  /**
   * @details
   * The set bit of the pin is written to BSRR, which needs no
   * read-modify-write sequence.
   */
  void
  led_green::turn_on (void)
  {
    GPIOB->BSRR = GPIO_BSRR_BS0;
  }

  /**
   * @details
   * The reset bit of the pin is written to BSRR, which needs no
   * read-modify-write sequence.
   */
  void
  led_green::turn_off (void)
  {
    GPIOB->BSRR = GPIO_BSRR_BR0;
  }

  /**
   * @details
   * The bit of the pin is inverted in the output data register (ODR).
   */
  void
  led_green::toggle (void)
  {
    GPIOB->ODR = GPIOB->ODR ^ GPIO_ODR_OD0;
  }

  /**
   * @details
   * Both mode bits of the pin are set in MODER, which selects the
   * analog mode; the output type, the speed, and the pull settings
   * do not matter in this mode.
   */
  void
  led_green::power_down (void)
  {
    GPIOB->MODER = GPIOB->MODER | GPIO_MODER_MODER0_Msk;
  }

} // namespace platform

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

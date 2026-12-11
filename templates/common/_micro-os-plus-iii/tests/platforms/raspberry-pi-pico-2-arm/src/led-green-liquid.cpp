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
 * The driver uses the RP2350 CMSIS register structures (SIO,
 * IO_BANK0, PADS_BANK0, and RESETS), with the bit-field names of the
 * register headers of the Pico SDK; no SDK library is linked.
 */

// ----------------------------------------------------------------------------

#include "raspberry-pi-pico-2-arm/led-green.h"

#include <cmsis_device.h>

// Only the register-definition headers of the Pico SDK are used below (no
// SDK library is linked); they provide the bit-field names used to drive
// GPIO25, with the CMSIS register structures of `<cmsis_device.h>`
// (RP2350.h), as the system clock driver of the device package does.
#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
// PICO_RP2350A is defined only by the CMake build of the SDK.
#pragma GCC diagnostic ignored "-Wundef"
#endif // defined(__GNUC__)

#include "hardware/platform_defs.h"
#include "hardware/regs/io_bank0.h"
#include "hardware/regs/pads_bank0.h"
#include "hardware/regs/resets.h"

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

#include <cstdint>

// ----------------------------------------------------------------------------

// The SIO, IO_BANK0, PADS_BANK0, and RESETS macros expand to C-style
// pointer casts (for example `((SIO_Type*) SIO_BASE)`); silence the
// resulting warning at each expansion site below, since
// `<cmsis_device.h>` covers only the casts made while parsing RP2350.h
// itself.
#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wold-style-cast"
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

namespace platform
{
  /**
   * @brief The mask of the LED pin in the SIO registers.
   *
   * @details
   * The green LED of the Raspberry Pi Pico 2 is wired to GPIO25, as on
   * the Raspberry Pi Pico.
   */
  static constexpr std::uint32_t led_pin_mask = 1u << 25;

  /**
   * @details
   * IO_BANK0, PADS_BANK0, and SIO are clocked from clk_sys, which runs
   * (from the ring oscillator) right after reset, so no clock needs to
   * be configured here, unlike for the peripherals fed by clk_peri.
   * The clk_sys gates of these blocks (CLOCKS->WAKE_EN0) are open after
   * reset, and nothing in this platform closes them.
   *
   * Releasing the blocks from reset is harmless if the boot ROM already
   * did it. The output is driven low before it is enabled, so that the
   * LED does not flash while SIO_OUT holds its reset value.
   */
  void
  led_green::power_up (void)
  {
    RESETS->RESET
        &= ~(RESETS_RESET_IO_BANK0_BITS | RESETS_RESET_PADS_BANK0_BITS);
    while ((RESETS->RESET_DONE
            & (RESETS_RESET_IO_BANK0_BITS | RESETS_RESET_PADS_BANK0_BITS))
           != (RESETS_RESET_IO_BANK0_BITS | RESETS_RESET_PADS_BANK0_BITS))
      {
        // Busy wait for both blocks to come out of reset.
      }

    // Route GPIO25 to SIO (plain digital I/O), leaving the drive, pull,
    // and Schmitt trigger settings of the pad at their reset values.
    IO_BANK0->GPIO25_CTRL = (IO_BANK0_GPIO25_CTRL_FUNCSEL_VALUE_SIO_25
                             << IO_BANK0_GPIO25_CTRL_FUNCSEL_LSB);

    // Unlike on the RP2040, the RP2350 pads are isolated after each
    // reset (ISO is 1); while isolated, the pad ignores the output of
    // SIO, and the LED stays off. Remove the isolation after the
    // function is selected, in the order of the `gpio_set_function()`
    // function of the Pico SDK.
    PADS_BANK0->GPIO25 &= ~PADS_BANK0_GPIO25_ISO_BITS;

    SIO->GPIO_OUT_CLR = led_pin_mask;
    SIO->GPIO_OE_SET = led_pin_mask;
  }

  /**
   * @details
   * The LED is active high.
   */
  void
  led_green::turn_on (void)
  {
    SIO->GPIO_OUT_SET = led_pin_mask;
  }

  /**
   * @details
   * The LED is active high.
   */
  void
  led_green::turn_off (void)
  {
    SIO->GPIO_OUT_CLR = led_pin_mask;
  }

  /**
   * @details
   * The XOR register of SIO inverts the output atomically.
   */
  void
  led_green::toggle (void)
  {
    SIO->GPIO_OUT_XOR = led_pin_mask;
  }

  /**
   * @details
   * The output driver is disabled first, then the pin is returned to its
   * reset function.
   */
  void
  led_green::power_down (void)
  {
    SIO->GPIO_OE_CLR = led_pin_mask;
    IO_BANK0->GPIO25_CTRL = (IO_BANK0_GPIO25_CTRL_FUNCSEL_VALUE_NULL
                             << IO_BANK0_GPIO25_CTRL_FUNCSEL_LSB);
  }
} // namespace platform

// ----------------------------------------------------------------------------

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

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
 * @brief Declarations of the driver of the green LED of the board.
 *
 * @details
 * Declares the `platform::led_green` class, used by `src/hooks.cpp` to
 * turn the LED on once the hardware is initialised. The header is
 * C++ only; the definitions are in `src/led-green.cpp`.
 */

#ifndef PLATFORM_RASPBERRY_PI_PICO_2_ARM_LED_GREEN_H_
#define PLATFORM_RASPBERRY_PI_PICO_2_ARM_LED_GREEN_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

// ----------------------------------------------------------------------------

namespace platform
{
  /**
   * @brief Driver of the green LED of the Raspberry Pi Pico 2.
   *
   * @details
   * The LED is wired to GPIO25, and is active high. The driver uses the
   * RP2350 CMSIS register structures (SIO, IO_BANK0, PADS_BANK0, and
   * RESETS) directly, as the system clock driver of the device package
   * does; it calls no Pico SDK function.
   */
  class led_green
  {
  public:
    /**
     * @brief Construct the driver.
     *
     * @details
     * The constructor does not access the hardware; the pin is
     * configured only by `power_up()`.
     */
    led_green () = default;

    /**
     * @brief Deleted copy constructor.
     *
     * @details
     * The driver represents a unique hardware resource.
     */
    led_green (const led_green&) = delete;

    /**
     * @brief Deleted copy assignment.
     *
     * @details
     * The driver represents a unique hardware resource.
     *
     * @return Not applicable.
     */
    led_green&
    operator= (const led_green&)
        = delete;

    /**
     * @brief Destroy the driver.
     *
     * @details
     * The destructor leaves the pin unchanged.
     */
    ~led_green () = default;

    /**
     * @brief Configure the pin as an output, with the LED off.
     *
     * @details
     * It releases IO_BANK0 and PADS_BANK0 from reset, routes GPIO25 to
     * SIO, removes the isolation of the pad, and enables the output,
     * driven low.
     */
    void
    power_up (void);

    /**
     * @brief Turn the LED on.
     *
     * @details
     * It drives GPIO25 high.
     */
    void
    turn_on (void);

    /**
     * @brief Turn the LED off.
     *
     * @details
     * It drives GPIO25 low.
     */
    void
    turn_off (void);

    /**
     * @brief Invert the state of the LED.
     *
     * @details
     * It uses the atomic XOR register of SIO, so it needs no
     * read-modify-write sequence.
     */
    void
    toggle (void);

    /**
     * @brief Release the pin.
     *
     * @details
     * It disables the output driver and returns GPIO25 to its reset
     * function (NULL, not routed to any peripheral); the pad is not
     * isolated again, as in the `gpio_deinit()` function of the Pico SDK.
     */
    void
    power_down (void);
  };
} // namespace platform

// ----------------------------------------------------------------------------

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // PLATFORM_RASPBERRY_PI_PICO_2_ARM_LED_GREEN_H_

// ----------------------------------------------------------------------------

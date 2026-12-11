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

#ifndef PLATFORM_NUCLEO_F767ZI_LED_GREEN_H_
#define PLATFORM_NUCLEO_F767ZI_LED_GREEN_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

// ----------------------------------------------------------------------------

namespace platform
{
  /**
   * @brief Driver of the green LED of the Nucleo-F767ZI.
   *
   * @details
   * The LED (LD1) is wired to PB0, and is active high. The driver uses
   * the STM32F767 CMSIS register structures (`RCC` and `GPIOB`)
   * directly, as the system clock driver of the device does; it calls
   * no HAL or BSP function.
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
     * It enables the GPIOB clock, drives the pin low, and configures
     * PB0 as a general purpose output, push-pull, low speed, with no
     * pull-up or pull-down.
     */
    void
    power_up (void);

    /**
     * @brief Turn the LED on.
     *
     * @details
     * It drives PB0 high.
     */
    void
    turn_on (void);

    /**
     * @brief Turn the LED off.
     *
     * @details
     * It drives PB0 low.
     */
    void
    turn_off (void);

    /**
     * @brief Invert the state of the LED.
     *
     * @details
     * It inverts the output data bit; the read-modify-write sequence
     * is not atomic, so it must not be used concurrently with other
     * writes to the output data register of GPIOB.
     */
    void
    toggle (void);

    /**
     * @brief Release the pin.
     *
     * @details
     * It sets PB0 in analog mode, which differs from its reset mode
     * (floating input); the GPIOB clock is left enabled, since other
     * pins of the port may use it.
     */
    void
    power_down (void);
  };
} // namespace platform

// ----------------------------------------------------------------------------

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // PLATFORM_NUCLEO_F767ZI_LED_GREEN_H_

// ----------------------------------------------------------------------------

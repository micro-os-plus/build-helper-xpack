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

#ifndef PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_LED_GREEN_H_
#define PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_LED_GREEN_H_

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
   * The LED is wired to `PICO_DEFAULT_LED_PIN` (GPIO25 on the Pico 2),
   * and is active high. The driver is implemented with the GPIO driver
   * of the Pico SDK (`hardware_gpio`).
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
     * It routes the pin to SIO, with the output latch low
     * (`gpio_init()`), then enables the output driver
     * (`gpio_set_dir()`).
     */
    void
    power_up (void);

    /**
     * @brief Turn the LED on.
     *
     * @details
     * It drives the pin high (`gpio_put()`).
     */
    void
    turn_on (void);

    /**
     * @brief Turn the LED off.
     *
     * @details
     * It drives the pin low (`gpio_put()`).
     */
    void
    turn_off (void);

    /**
     * @brief Invert the state of the LED.
     *
     * @details
     * It uses the atomic XOR register of SIO (`gpio_xor_mask()`), so it
     * needs no read-modify-write sequence.
     */
    void
    toggle (void);

    /**
     * @brief Release the pin.
     *
     * @details
     * It returns the pin to its reset function (NULL, not routed to any
     * peripheral, so no longer driven), with `gpio_deinit()`.
     */
    void
    power_down (void);
  };
} // namespace platform

// ----------------------------------------------------------------------------

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_LED_GREEN_H_

// ----------------------------------------------------------------------------

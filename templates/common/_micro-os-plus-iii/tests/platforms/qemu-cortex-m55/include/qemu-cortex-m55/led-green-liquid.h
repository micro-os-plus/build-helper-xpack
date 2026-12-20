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
 * @brief The driver of the green LED emulated by QEMU.
 *
 * @details
 * Declares and defines the `platform::led_green` class, used by
 * `blink-led.h`. All the definitions are inline, so the tests that do not
 * use the LED are not affected. The header is C++ only.
 */

#ifndef PLATFORM_QEMU_CORTEX_M55_LED_GREEN_H_
#define PLATFORM_QEMU_CORTEX_M55_LED_GREEN_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

// ----------------------------------------------------------------------------

#include <cstdint>

// ----------------------------------------------------------------------------

namespace platform
{
  /**
   * @brief Driver of the first green LED of the `mps3-an547` board.
   *
   * @details
   * The LED is named `USERLED0` by QEMU, and is controlled by bit 0 of the
   * LED register, the first register of the FPGA I/O block. QEMU does not
   * display it; it only reports the changes, with the
   * `led_change_intensity` trace event.
   */
  class led_green
  {
  public:
    /**
     * @brief Construct the driver.
     *
     * @details
     * The constructor does not access the hardware.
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
     * The destructor leaves the LED unchanged.
     */
    ~led_green () = default;

    /**
     * @brief Prepare the LED, and turn it off.
     *
     * @details
     * The register needs no configuration. If this is the first access to
     * the register, the other LEDs controlled by it are also turned off.
     */
    void
    power_up (void);

    /**
     * @brief Turn the LED on.
     *
     * @details
     * It sets the bit of the LED.
     */
    void
    turn_on (void);

    /**
     * @brief Turn the LED off.
     *
     * @details
     * It clears the bit of the LED.
     */
    void
    turn_off (void);

    /**
     * @brief Invert the state of the LED.
     *
     * @details
     * The read-modify-write sequence is not atomic, so it must not be
     * used concurrently with other writes to the LED register.
     */
    void
    toggle (void);

    /**
     * @brief Release the LED.
     *
     * @details
     * There is nothing to release; the function exists for compatibility
     * with the drivers of the physical boards.
     */
    void
    power_down (void);

  private:
    /**
     * @brief Get the LED register.
     *
     * @details
     * The CMSIS device header of the emulated device does not define the
     * registers of the board, so the address is given here; the tests run
     * in the secure state, so it is the secure alias.
     *
     * @return A reference to the register.
     */
    static volatile std::uint32_t&
    led_register (void);

    /**
     * @brief The bit of the LED in the register.
     *
     * @details
     * Bit 0 is `USERLED0`.
     */
    static constexpr std::uint32_t led_mask = (1U << 0);
  };

  // --------------------------------------------------------------------------

  /**
   * @details
   * The board has the LED register at 0x59302000.
   */
  inline volatile std::uint32_t&
  led_green::led_register (void)
  {
    return *reinterpret_cast<volatile std::uint32_t*> (0x59302000U);
  }

  /**
   * @details
   * After reset the register reads 0, although QEMU reports all the LEDs
   * as on, so the first write also turns the other LEDs off.
   */
  inline void
  led_green::power_up (void)
  {
    turn_off ();
  }

  /**
   * @details
   * The register is not changed with a compound assignment, which is
   * deprecated by C++20 for volatile objects; GCC 11 warns about it.
   */
  inline void
  led_green::turn_on (void)
  {
    led_register () = led_register () | led_mask;
  }

  /**
   * @details
   * As for `turn_on()`, without a compound assignment.
   */
  inline void
  led_green::turn_off (void)
  {
    led_register () = led_register () & ~led_mask;
  }

  /**
   * @details
   * As for `turn_on()`, without a compound assignment.
   */
  inline void
  led_green::toggle (void)
  {
    led_register () = led_register () ^ led_mask;
  }

  /**
   * @details
   * It does nothing.
   */
  inline void
  led_green::power_down (void)
  {
  }

} // namespace platform

// ----------------------------------------------------------------------------

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // PLATFORM_QEMU_CORTEX_M55_LED_GREEN_H_

// ----------------------------------------------------------------------------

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
 * @brief Declarations of the system clock driver of the STM32H533.
 *
 * @details
 * It declares the `device::system_clock` class, and its instance,
 * `system_clock`. The header is C++ only; the definitions are in
 * `src/system-clock.cpp`.
 */

// ----------------------------------------------------------------------------

#ifndef DEVICE_STM32H533RE_SYSTEM_CLOCK_H_
#define DEVICE_STM32H533RE_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

// ----------------------------------------------------------------------------

#include <cstdint>

// ----------------------------------------------------------------------------

namespace device
{
  /**
   * @brief Driver of the STM32H533 system clock.
   *
   * @details
   * It brings the system clock up to 250 MHz, the maximum of the device,
   * from HSE, fed by the 24 MHz X3 crystal of the Nucleo-H533RE board
   * (populated and selected by default on this board, unlike the
   * Nucleo-F411RE and Nucleo-F767ZI, whose HSE is the MCO output of the
   * ST-LINK), via PLL1; it also reads the frequency back.
   *
   * It is implemented directly on the CMSIS `RCC`, `FLASH`, and `PWR`
   * register structures of `<cmsis_device.h>`; no HAL function is
   * called. The clock tree matches the `stm32cubemx.ioc` configuration
   * of the device package.
   *
   * The class has no state; the device defines one instance,
   * `system_clock`, which is used by the platform hooks and by
   * `SystemCoreClockUpdate()`.
   */
  class system_clock
  {
  public:
    /**
     * @brief Construct the driver.
     *
     * @details
     * The constructor does not access the hardware; the clock is
     * configured only by `initialise()`.
     */
    system_clock () = default;

    /**
     * @brief Deleted copy constructor.
     *
     * @details
     * The driver represents a unique hardware resource.
     */
    system_clock (const system_clock&) = delete;

    /**
     * @brief Deleted copy assignment.
     *
     * @details
     * The driver represents a unique hardware resource.
     *
     * @return Not applicable.
     */
    system_clock&
    operator= (const system_clock&)
        = delete;

    /**
     * @brief Destroy the driver.
     *
     * @details
     * The destructor leaves the clock configuration unchanged.
     */
    ~system_clock () = default;

    /**
     * @brief Bring the system clock up.
     *
     * @details
     * It selects the voltage scale 0 (required above about 200 MHz),
     * starts HSE on the crystal, configures PLL1 for 250 MHz, sets the
     * flash latency (5 wait states) and the high-frequency write delay,
     * and switches SYSCLK to PLL1, with AHB (HCLK), APB1, APB2, and
     * APB3 undivided.
     *
     * It uses no global variable, so it can be called from
     * `os_startup_initialize_hardware_early()`, before the `.data` and
     * `.bss` sections are initialised.
     *
     * @return The resulting HCLK frequency, in Hz.
     */
    std::uint32_t
    initialise (void);

    /**
     * @brief Get the current system clock frequency.
     *
     * @details
     * It reads back the configuration registers (RCC_PLL1CFGR,
     * RCC_PLL1DIVR, RCC_PLL1FRACR, and RCC_CFGR2) and computes the
     * frequency; it assumes that SYSCLK is sourced from PLL1, fed from
     * HSE, as configured by `initialise()`.
     *
     * @return The current HCLK frequency, in Hz.
     */
    std::uint32_t
    clock_get_frequency_hz (void);
  };
} // namespace device

// ----------------------------------------------------------------------------

/**
 * @brief The system clock driver of the device.
 *
 * @details
 * Defined in `src/system-stm32h533xx.cpp`. Since the driver has no
 * state, a single instance serves both to bring the clock up, from
 * `os_startup_initialize_hardware_early()`, and to read it back, from
 * `SystemCoreClockUpdate()`.
 */
extern device::system_clock system_clock;

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // DEVICE_STM32H533RE_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------

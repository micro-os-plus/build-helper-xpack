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
 * @brief Declarations of the system clock driver of the STM32F411.
 *
 * @details
 * It declares the `device::system_clock` class, and its instance,
 * `system_clock`. The header is C++ only; the definitions are in
 * `src/system-clock.cpp`.
 */

// ----------------------------------------------------------------------------

#ifndef DEVICE_STM32F411RE_SYSTEM_CLOCK_H_
#define DEVICE_STM32F411RE_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

#include <cstdint>

namespace device
{
  /**
   * @brief Driver of the STM32F411 system clock.
   *
   * @details
   * It brings the system clock up to 96 MHz, from HSE, via the main PLL; it
   * also reads the frequency back. The Nucleo-F411RE has no HSE crystal:
   * PH0-OSC_IN is fed an 8 MHz clock signal by the MCO output of the
   * ST-LINK, so HSE is used in bypass mode (`RCC_CR_HSEBYP`), not as a
   * resonator. The frequency is that of the CubeMX code of the
   * `nucleo-f411re-cubemx` platforms (which uses HSI), below the 100 MHz
   * maximum of the device.
   *
   * It is implemented directly on the CMSIS `RCC`, `FLASH`, and `PWR`
   * register structures of `<cmsis_device.h>`; no HAL function is called.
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
     * The constructor does not access the hardware; the clock is configured
     * only by `initialise()`.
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
     * It sets the flash latency (3 wait states) and enables the prefetch
     * buffer, the instruction cache, and the data cache, selects the
     * voltage scale 1 (required above 64 MHz), starts HSE in bypass mode,
     * configures the main PLL for 96 MHz, and switches SYSCLK to it, with
     * AHB (HCLK) and APB2 undivided, and APB1 divided by 2 (48 MHz, below
     * its 50 MHz maximum).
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
     * It reads back the configuration registers (RCC_PLLCFGR and RCC_CFGR)
     * and computes the frequency; it assumes that SYSCLK is sourced from
     * the main PLL, fed from HSE, as configured by `initialise()`.
     *
     * @return The current HCLK frequency, in Hz.
     */
    std::uint32_t
    clock_get_frequency_hz (void);
  };
} // namespace device

/**
 * @brief The system clock driver of the device.
 *
 * @details
 * Defined in `src/system-stm32f411xe.cpp`. Since the driver has no
 * state, a single instance serves both to bring the clock up, from
 * `os_startup_initialize_hardware_early()`, and to read it back, from
 * `SystemCoreClockUpdate()`.
 */
extern device::system_clock system_clock;

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // DEVICE_STM32F411RE_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------

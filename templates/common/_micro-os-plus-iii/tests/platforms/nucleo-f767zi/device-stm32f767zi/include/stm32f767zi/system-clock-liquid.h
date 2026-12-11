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
 * @brief Declarations of the system clock driver of the STM32F767.
 *
 * @details
 * It declares the `device::system_clock` class, and its instance,
 * `system_clock`. The header is C++ only; the definitions are in
 * `src/system-clock.cpp`.
 */

// ----------------------------------------------------------------------------

#ifndef STM32F767ZI_SYSTEM_CLOCK_H_
#define STM32F767ZI_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

#include <cstdint>

namespace device
{
  /**
   * @brief Driver of the STM32F767 system clock.
   *
   * @details
   * It brings the system clock up to 216 MHz, the maximum of the device,
   * from HSE, via the main PLL; it also reads the frequency back.
   * PH0/OSC_IN of the Nucleo-F767ZI is fed the MCO output of the ST-LINK,
   * at a nominal 16 MHz (`RCC.HSE_VALUE` in the `stm32cubemx.ioc` of the
   * device package), so HSE is used in bypass mode, not as a resonator. HSE
   * is preferred to HSI, which is accurate only to about 1% over
   * temperature. The clock tree is that of the CubeMX code of the
   * `nucleo-f767zi-cubemx` platforms.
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
     * It selects the voltage scale 1, starts HSE in bypass mode, configures
     * the main PLL for 216 MHz, enables the Over-Drive mode (required above
     * 180 MHz), sets the flash latency (7 wait states) and enables the
     * prefetch buffer and the ART accelerator, and switches SYSCLK to the
     * PLL, with AHB (HCLK) undivided, APB1 divided by 4 (54 MHz, its
     * maximum), and APB2 by 2 (108 MHz, its maximum).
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
 * Defined in `src/system-stm32f767xx.cpp`. Since the driver has no
 * state, a single instance serves both to bring the clock up, from
 * `os_startup_initialize_hardware_early()`, and to read it back, from
 * `SystemCoreClockUpdate()`.
 */
extern device::system_clock system_clock;

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // STM32F767ZI_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------

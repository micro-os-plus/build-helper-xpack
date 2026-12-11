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
 * @brief Declarations of the system clock driver of the STM32H745.
 *
 * @details
 * It declares the `device::system_clock` class, and its instance,
 * `system_clock`. The header is C++ only; the definitions are in
 * `src/system-clock.cpp`.
 */

// ----------------------------------------------------------------------------

#ifndef PLATFORM_STM32H745ZI_CM4_SYSTEM_CLOCK_H_
#define PLATFORM_STM32H745ZI_CM4_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

#include <cstdint>

namespace device
{
  /**
   * @brief Driver of the STM32H745 system clock, for the Cortex-M4 core.
   *
   * @details
   * The supply, the voltage scaling, the oscillators, the PLLs, and the bus
   * dividers are shared by both cores. The Cortex-M4 core runs from the AHB
   * clock, 200 MHz at most. When the Cortex-M7 core is halted, as in the
   * tests, `initialise()` configures the clock tree, with the same sequence
   * as the Cortex-M7 core (see the `nucleo-h745zi-cm7` platform): HSE in
   * bypass mode, fed by the 8 MHz MCO output of the ST-LINK, and PLL1, for
   * a 400 MHz SYSCLK and a 200 MHz AHB clock.
   *
   * It is implemented directly on the CMSIS `RCC`, `FLASH`, and `PWR`
   * register structures of `<cmsis_device.h>`; no HAL function is called.
   * The class has no state.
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
     * When the Cortex-M7 core has already switched SYSCLK to PLL1, it only
     * reads the frequency back; otherwise it configures the supply (direct
     * SMPS) and the voltage scale 1, starts HSE in bypass mode, configures
     * PLL1 for a 400 MHz SYSCLK, sets the flash latency, divides the bus
     * clocks (the AHB clock by 2, 200 MHz), and switches SYSCLK to PLL1.
     * The check avoids reconfiguring the clock that the other core runs
     * from.
     *
     * It uses no global variable, so it can be called from
     * `os_startup_initialize_hardware_early()`, before the `.data` and
     * `.bss` sections are initialised.
     *
     * @return The resulting AHB clock frequency (the clock of the
     * Cortex-M4 core), in Hz.
     */
    std::uint32_t
    initialise (void);

    /**
     * @brief Get the current system clock frequency.
     *
     * @details
     * It reads back the configuration registers (RCC_CFGR, RCC_CR,
     * RCC_PLLCKSELR, RCC_PLL1DIVR, and RCC_D1CFGR) and computes the
     * frequency, for any SYSCLK source (HSI, CSI, HSE, or PLL1, which it
     * assumes fed from HSE).
     *
     * @return The current AHB clock frequency (the clock of the
     * Cortex-M4 core), in Hz.
     */
    std::uint32_t
    clock_get_frequency_hz (void);
  };
} // namespace device

/**
 * @brief The system clock driver of the device.
 *
 * @details
 * Defined in `src/system-stm32h745xx.cpp`. Since the driver has no
 * state, a single instance serves both to bring the clock up, from
 * `os_startup_initialize_hardware_early()`, and to read it back, from
 * `SystemCoreClockUpdate()`.
 */
extern device::system_clock system_clock;

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // PLATFORM_STM32H745ZI_CM4_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------

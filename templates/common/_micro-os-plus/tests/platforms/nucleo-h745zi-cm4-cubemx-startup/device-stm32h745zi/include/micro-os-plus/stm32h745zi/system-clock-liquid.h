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

// ----------------------------------------------------------------------------

#ifndef MICRO_OS_PLUS_STM32H745ZI_SYSTEM_CLOCK_H_
#define MICRO_OS_PLUS_STM32H745ZI_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

#include <cstdint>

namespace device
{
  // Driver configuring and reading back the STM32H745 system clock, for the
  // Cortex-M4 core; implemented directly on the CMSIS `RCC` register
  // struct (no HAL calls).
  //
  // The supply, the voltage scaling, the oscillators, the PLLs, and the bus
  // dividers are shared by both cores. The Cortex-M4 core uses the AHB
  // clock, 200 MHz at most; when the Cortex-M7 core is halted, as in the
  // tests, initialise() configures them, with the same sequence as the
  // Cortex-M7 core (see the nucleo-h745zi-cm7 platform).
  class system_clock
  {
  public:
    system_clock () = default;

    system_clock (const system_clock&) = delete;
    system_clock&
    operator= (const system_clock&)
        = delete;

    ~system_clock () = default;

    // Configure the clock tree (HSE bypass, PLL1, 200 MHz AHB), unless the
    // Cortex-M7 core has already switched SYSCLK to PLL1; returns the CPU
    // clock frequency (the AHB clock), in Hz.
    std::uint32_t
    initialise (void);

    // Read back the clock configuration registers (RCC_CFGR, RCC_PLLCKSELR,
    // RCC_PLL1DIVR, RCC_D1CFGR) and compute the current AHB clock
    // frequency, in Hz.
    std::uint32_t
    clock_get_frequency_hz (void);
  };
} // namespace device

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // MICRO_OS_PLUS_STM32H745ZI_SYSTEM_CLOCK_H_

// ----------------------------------------------------------------------------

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
  // Driver reading back the STM32H745 system clock configuration, for the
  // Cortex-M4 core; implemented directly on the CMSIS `RCC` register
  // struct (no HAL calls).
  //
  // The supply, the voltage scaling, the oscillators, the PLLs, and the bus
  // dividers are shared by both cores, and are configured by the Cortex-M7
  // core (see the nucleo-h745zi-cm7 platform), which then releases the
  // Cortex-M4 core.
  class system_clock
  {
  public:
    system_clock () = default;

    system_clock (const system_clock&) = delete;
    system_clock&
    operator= (const system_clock&)
        = delete;

    ~system_clock () = default;

    // Nothing to configure; returns the CPU clock frequency (the AHB
    // clock), in Hz, as set by the Cortex-M7 core.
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

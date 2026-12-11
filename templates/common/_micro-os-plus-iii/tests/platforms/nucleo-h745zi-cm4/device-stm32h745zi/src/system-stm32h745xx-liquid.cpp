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
 * @brief The CMSIS system functions of the STM32H745.
 *
 * @details
 * It defines `SystemCoreClock`, `SystemInit()`, and
 * `SystemCoreClockUpdate()`, on top of the system clock driver; they
 * replace those of the CubeMX-generated `system_stm32h7xx.c`, which the
 * device package compiles, but the platform does not link.
 *
 * `system_stm32h7xx.h` (included via `<cmsis_device.h>`) declares them
 * in its own `extern "C"` block, so the definitions have the C language
 * linkage.
 */

// ----------------------------------------------------------------------------

#include "stm32h745zi/system-clock.h"

#include <cmsis_device.h>

#include <cstdint>

// ----------------------------------------------------------------------------

// They replace the CubeMX-generated `system_stm32h7xx.c`, which is not
// built.
//
// `system_stm32h7xx.h` (included via `<cmsis_device.h>`) declares
// `SystemCoreClock`, `SystemInit()`, and `SystemCoreClockUpdate()` in its
// own `extern "C"` block, so the definitions below must have the C
// language linkage.

/**
 * @brief The frequency of the core clock, in Hz.
 *
 * @details
 * Unlike the CubeMX-generated definition, it has no initialiser, so it
 * is in `.bss`; it is set by `SystemCoreClockUpdate()`, after `.bss` is
 * cleared.
 */
/**
 * @brief The frequency of the core clock, in Hz.
 *
 * @details
 * Unlike the CubeMX-generated definition, it has no initialiser, so it
 * is in `.bss`; it is set by `SystemCoreClockUpdate()`, after `.bss` is
 * cleared.
 */
extern "C" uint32_t SystemCoreClock;
uint32_t SystemCoreClock;

/**
 * @details
 * Since the driver has no state, this instance is used both to bring
 * the clock up and to read it back.
 */
device::system_clock system_clock;

/**
 * @brief Initialise the system.
 *
 * @details
 * µOS++ IIIe calls it from the default
 * `os_startup_initialize_hardware_early()`; the platform overrides that
 * hook to bring the clock up, so this function is normally not called.
 * It only updates `SystemCoreClock`; the FPU and the vector table are
 * configured by the `Reset_Handler()` of µOS++ IIIe.
 */
extern "C" void
SystemInit (void)
{
  SystemCoreClockUpdate ();
}

/**
 * @brief Update `SystemCoreClock` from the clock registers.
 *
 * @details
 * It reads the frequency back via the `system_clock` driver.
 */
extern "C" void
SystemCoreClockUpdate (void)
{
  SystemCoreClock = system_clock.clock_get_frequency_hz ();
}

// ----------------------------------------------------------------------------

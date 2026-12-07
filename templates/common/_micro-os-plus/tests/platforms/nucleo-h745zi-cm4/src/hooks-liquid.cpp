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

#include "micro-os-plus/platform.h"
#include "micro-os-plus/startup.h"
#include "micro-os-plus/diag/trace.h"

// ----------------------------------------------------------------------------

// The vector table of this image, placed by the linker script at the beginning
// of the second flash bank (the first one holds the Cortex-M7 image).
extern "C" uint32_t _interrupt_vectors[];

// The address of the Vector Table Offset Register (SCB->VTOR); the CMSIS
// `SCB` macro uses an old-style cast, rejected by the project warnings.
constexpr uint32_t scb_vtor_address = 0xE000ED08UL;

// ----------------------------------------------------------------------------

using namespace micro_os_plus;

// ----------------------------------------------------------------------------

// The onboard green LED, used to signal general board activity.
platform::led_green activity_led;

// ----------------------------------------------------------------------------

// Called from _start(), before the data & bss sections are initialised;
// brings the system clock up, as configured by the original
// STM32CubeMX project (device-stm32h745zi/README.md), so the rest of the
// initialisations run at the intended frequency.
// Requires MICRO_OS_PLUS_STARTUP_INITIALISE_HARDWARE_EARLY_ENABLED
// (startup-defines.h).
int
micro_os_plus_startup_initialise_hardware_early_hook (void)
{
  // The reset fetches the vectors from the boot address of the core, which is
  // configured in the option bytes; point VTOR explicitly to the vector table
  // of this image, so that the exceptions and the interrupts never use the
  // table of the Cortex-M7 image, or whatever the boot address designates.
  *reinterpret_cast<volatile uint32_t*> (scb_vtor_address)
      = reinterpret_cast<uint32_t> (_interrupt_vectors);

  SystemCoreClock = system_clock.initialise ();

  return 0;
}

// ----------------------------------------------------------------------------

// Called from micro_os_plus_startup_run_main(), after the data & bss
// sections are initialised; replaces the CubeMX-generated `main()`
// (formerly renamed to this same function via `#define main`, now
// removed from the build, see device-stm32h745zi/CMakeLists.txt), which used to
// call the HAL's `HAL_Init()`/`SystemClock_Config()`/`MX_GPIO_Init()`.
// `SystemInit()` (device-stm32h745zi/src/system-stm32h745xx.cpp, not the
// CubeMX-generated one) refreshes `SystemCoreClock` from the
// still-correctly-configured RCC hardware registers via
// `SystemCoreClockUpdate()`; it does not touch the FPU access bits or
// the vector table offset, both already handled earlier, in the
// architecture-cortexm `Reset_Handler`.
// Requires MICRO_OS_PLUS_STARTUP_INITIALISE_HARDWARE_ENABLED
// (startup-defines.h).
int
micro_os_plus_startup_initialise_hardware_hook (void)
{
  SystemInit ();

  trace::printf ("SystemCoreClock: %lu Hz\n", SystemCoreClock);

  return 0;
}

// ----------------------------------------------------------------------------

// Called from micro_os_plus_startup_run_main(), after the static
// initialisers have run. `led_green` has no data members and a
// trivial default constructor, so there is no actual ordering hazard
// here; post_init_array_hook is used simply as the conventional point,
// once the C++ runtime is fully up, to touch peripherals.
// Requires MICRO_OS_PLUS_STARTUP_POST_INIT_ARRAY_ENABLED (startup-defines.h).
int
micro_os_plus_startup_post_init_array_hook (void)
{
  activity_led.power_up ();
  activity_led.turn_on ();

  return 0;
}

// Called from micro_os_plus_startup_exit() right before the
// application session terminates (semihosting exit or hardware reset).
// Requires MICRO_OS_PLUS_STARTUP_FINALISE_HARDWARE_ENABLED
// (startup-defines.h).
void
micro_os_plus_startup_finalise_hardware_hook (void)
{
  activity_led.turn_off ();
  activity_led.power_down ();
}

// ----------------------------------------------------------------------------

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
#include "micro-os-plus/stm32h745zi/system-clock.h"
#include "micro-os-plus/diag/trace.h"

// ----------------------------------------------------------------------------

// The onboard green LED, used to signal general board activity.
// `micro_os_plus_startup_initialise_hardware_hook()` below already
// calls the CubeMX-generated `cubemx_main()`, which configures the LD1
// pin; the CubeMX project of the Cortex-M4 core has no clock configuration
// (the Cortex-M7 core does it), so the clock tree is configured there by
// `device::system_clock`, before it, and there is no
// `initialise_hardware_early_hook` here.
platform::led_green activity_led;

// ----------------------------------------------------------------------------

// Declared, but not exposed via a header, in the CubeMX-generated
// `stm32cubemx/CM4/Core/Src/main.c` of the
// `@micro-os-plus/device-stm32h745zit6-cubemx` package, where it is `main()`
// renamed via the `#define main cubemx_main` trick.
extern "C" int
cubemx_main (void);

// The vector table of this image, placed by the linker script at the beginning
// of the second flash bank (the first one holds the Cortex-M7 image).
extern "C" uint32_t _interrupt_vectors[];

// The address of the Vector Table Offset Register (SCB->VTOR); the CMSIS
// `SCB` macro uses an old-style cast, rejected by the project warnings.
constexpr uint32_t scb_vtor_address = 0xE000ED08UL;

// Called from micro_os_plus_startup_run_main(), after the data & bss
// sections are initialised, typically used to finalise the hardware
// setup.
// Requires MICRO_OS_PLUS_STARTUP_INITIALISE_HARDWARE_ENABLED
// (startup-defines.h).
int
micro_os_plus_startup_initialise_hardware_hook (void)
{
  // The reset fetches the vectors from the boot address of the core, which is
  // configured in the option bytes; point VTOR explicitly to the vector table
  // of this image, in the second flash bank, before `cubemx_main()` enables
  // the SysTick interrupt, so that the exceptions never use the table of the
  // Cortex-M7 image.
  *reinterpret_cast<volatile uint32_t*> (scb_vtor_address)
      = reinterpret_cast<uint32_t> (_interrupt_vectors);

  // The Cortex-M7 core stays halted in the tests, so configure the shared
  // clock tree here (200 MHz AHB, the maximum of the Cortex-M4 core), before
  // `HAL_Init()`, called by `cubemx_main()`, uses `SystemCoreClock` to set up
  // the SysTick timer. The configuration is skipped when the Cortex-M7 core
  // has already done it.
  device::system_clock system_clock;
  SystemCoreClock = system_clock.initialise ();

  cubemx_main ();

  micro_os_plus::trace::printf ("SystemCoreClock: %lu Hz\n", SystemCoreClock);

  return 0;
}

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

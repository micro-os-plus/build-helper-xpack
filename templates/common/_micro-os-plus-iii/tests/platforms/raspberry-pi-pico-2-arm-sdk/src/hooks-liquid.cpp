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
 * @brief The startup hooks of the platform.
 *
 * @details
 * It defines the hardware initialisation hooks of the µOS++ startup
 * code, which run the first initialisers of the runtime of the Pico
 * SDK, and turn the green LED on.
 */

// ----------------------------------------------------------------------------

#include "raspberry-pi-pico-2-arm-sdk/led-green.h"

#include <cmsis-plus/rtos/os-hooks.h>

#include <pico/runtime_init.h>

#include <cmsis_device.h>

// ----------------------------------------------------------------------------

/**
 * @brief The green LED of the board.
 *
 * @details
 * It signals that the hardware is initialised; it is turned on by
 * `os_startup_initialize_hardware()`, and stays on until the next reset
 * (it is not turned off at exit, since the only exit hook,
 * `os_terminate_goodbye()`, also displays the statistics of the RTOS).
 *
 * Its constructor does not access the hardware, so the object can be
 * used before the static constructors run.
 */
platform::led_green activity_led;

// ----------------------------------------------------------------------------

/**
 * @details
 * Called from `_start()` before the `.data` and `.bss` sections are
 * initialised. It does nothing: the clocks are configured by
 * `os_startup_initialize_hardware()`, since the SDK clock driver keeps
 * the frequencies in `.bss`, which `_start()` clears after this hook.
 *
 * It replaces the default of µOS++ IIIe, which calls `SystemInit()`;
 * the SDK `SystemInit()` (in `system_RP2350.c`) is a static constructor,
 * and runs later, with the other constructors.
 */
void
os_startup_initialize_hardware_early (void)
{
}

/**
 * @details
 * Called from `_start()` after the `.data` and `.bss` sections are
 * initialised, with the interrupts enabled, and before the trace output
 * and the static constructors are initialised.
 *
 * It calls the first SDK hardware initialisers, in the SDK order: the
 * resets of the boot ROM state (global and of the current core), the
 * early resets, the USB power down, the clocks (150 MHz from the 12 MHz
 * crystal), and the post-clock resets. It then enables the
 * coprocessors (the FPU, the double precision coprocessor, and the GPIO
 * coprocessor, used by the SDK GPIO driver of the LED), with the
 * barriers required after a change of CPACR, which the SDK function
 * does not issue.
 *
 * These initialisers are excluded from `__preinit_array` (by the
 * `PICO_RUNTIME_SKIP_INIT_*` definitions of the platform), so they run
 * only once; the other SDK initialisers (spin locks, boot locks, RAM
 * vector table, and so on) are in `__preinit_array`, and run later,
 * with the static constructors.
 *
 * The FPU itself is already enabled by `Reset_Handler()`, before
 * `_start()`, since the startup code may use it before this hook.
 *
 * It then stores the clock frequency in the CMSIS `SystemCoreClock`
 * variable, which the RTOS uses to configure SysTick, and turns the LED
 * on.
 */
void
os_startup_initialize_hardware (void)
{
  runtime_init_bootrom_reset ();
  runtime_init_per_core_bootrom_reset ();
  runtime_init_early_resets ();
  runtime_init_usb_power_down ();
  runtime_init_clocks ();
  runtime_init_post_clock_resets ();

  runtime_init_per_core_enable_coprocessors ();
  __DSB ();
  __ISB ();

  SystemCoreClockUpdate ();

  activity_led.power_up ();
  activity_led.turn_on ();
}

// ----------------------------------------------------------------------------

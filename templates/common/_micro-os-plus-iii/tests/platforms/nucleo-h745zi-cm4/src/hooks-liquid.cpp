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
 * code, which bring the system clock up, and turn the green LED on.
 */

// ----------------------------------------------------------------------------

#include "nucleo-h745zi-cm4/led-green.h"
#include "stm32h745zi/system-clock.h"

#include <cmsis-plus/rtos/os-hooks.h>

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
 * initialised, to configure the clock tree (the AHB clock of the
 * Cortex-M4 core at 200 MHz, from the 8 MHz MCO output of the ST-LINK,
 * in bypass mode, via PLL1), unless the Cortex-M7 core already did it,
 * so that the rest of the startup runs faster.
 * `system_clock.initialise()` uses no global variable.
 *
 * It replaces the default of µOS++ IIIe, which calls `SystemInit()`,
 * sets VTOR, and enables the FPU; on this platform `Reset_Handler()`
 * already sets VTOR and enables the FPU, before `_start()`.
 */
void
os_startup_initialize_hardware_early (void)
{
  system_clock.initialise ();
}

/**
 * @details
 * Called from `_start()` after the `.data` and `.bss` sections are
 * initialised, with the interrupts enabled, and before the trace output
 * and the static constructors are initialised.
 *
 * It stores the clock frequency in the CMSIS `SystemCoreClock` variable,
 * which the RTOS uses to configure SysTick, and turns the LED on.
 */
void
os_startup_initialize_hardware (void)
{
  SystemCoreClockUpdate ();

  activity_led.power_up ();
  activity_led.turn_on ();
}

// ----------------------------------------------------------------------------

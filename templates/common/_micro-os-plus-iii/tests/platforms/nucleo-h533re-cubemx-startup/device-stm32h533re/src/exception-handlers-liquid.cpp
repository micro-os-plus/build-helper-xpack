/*
 * DO NOT EDIT! Automatically generated from template file:
 * {{fromFilePath}}
 *
 * This file is part of the µOS++ project (https://micro-os-plus.github.io/).
 * Copyright (c) 2023-{{currentYear}} Liviu Ionescu. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose is hereby granted, under the terms of the MIT license.
 *
 * If a copy of the license was not distributed with this file, it can be
 * obtained from https://opensource.org/licenses/mit.
 */

/**
 * @file
 * @brief The exception handlers of the platform.
 *
 * @details
 * It defines `SysTick_Handler()`, which replaces the weak default of the
 * RTOS (that only returns). `PendSV_Handler()` is defined by the
 * Cortex-M port, and the other exception handlers are the weak defaults
 * of the RTOS, in `startup/exception-handlers.c`.
 */

// ----------------------------------------------------------------------------

#if defined(OS_USE_OS_APP_CONFIG_H)
#include <cmsis-plus/os-app-config.h>
#endif // defined(OS_USE_OS_APP_CONFIG_H)

#include <cmsis-plus/cortexm/exception-handlers.h>
#include <cmsis-plus/rtos/os-c-decls.h>

#include <cmsis_device.h>

// ----------------------------------------------------------------------------

/**
 * @brief The SysTick exception handler.
 *
 * @details
 * The RTOS uses SysTick as the system timer; the handler first advances
 * the HAL time base, required by the HAL timeouts and `HAL_Delay()`, then
 * forwards the tick to `os_systick_handler()`, which keeps track of the
 * time.
 */
void __attribute__ ((section (".after_vectors")))
SysTick_Handler (void)
{
  HAL_IncTick ();

  os_systick_handler ();
}

// ----------------------------------------------------------------------------

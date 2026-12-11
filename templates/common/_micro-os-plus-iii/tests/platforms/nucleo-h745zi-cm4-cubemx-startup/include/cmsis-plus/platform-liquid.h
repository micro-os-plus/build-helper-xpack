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
 * @brief Definitions of the `nucleo-h745zi-cm4-cubemx-startup` test platform.
 *
 * @details
 * Included by the `os-app-config.h` header of each test application,
 * so that the definitions are visible to the RTOS, to the port, and
 * to the tests. They select the semihosting implementation of the
 * system calls, and the interrupt handler used by the CMSIS RTOS
 * validator.
 */

#ifndef PLATFORM_NUCLEO_H745ZI_CM4_CUBEMX_STARTUP_PLATFORM_H_
#define PLATFORM_NUCLEO_H745ZI_CM4_CUBEMX_STARTUP_PLATFORM_H_

// ----------------------------------------------------------------------------

/**
 * @brief The name of the interrupt handler of the CMSIS RTOS validator.
 *
 * @details
 * The validator tests the interrupt handling by setting IRQ 0 pending with
 * `NVIC_SetPendingIRQ()`, and defines its handler under this name. It is
 * mapped to `WWDG_IRQHandler`, the window watchdog interrupt of the STM32
 * devices, which is IRQ 0.
 */
#define ARM_CMSIS_VALIDATOR_IRQHandler WWDG_IRQHandler

/**
 * @brief Use the semihosting implementation of the system calls.
 *
 * @details
 * The POSIX system calls used by the C library (for example
 * `__posix_open()` and `__posix_write()`), and `os_terminate()`, called
 * at exit, are implemented in `c-syscalls-semihosting.cpp` of the RTOS,
 * which forwards them to the host, through the debugger or the
 * emulator; the output of the tests and their exit code reach the host
 * this way.
 */
#define OS_USE_SEMIHOSTING_SYSCALLS

// ----------------------------------------------------------------------------

#endif /* PLATFORM_NUCLEO_H745ZI_CM4_CUBEMX_STARTUP_PLATFORM_H_ */

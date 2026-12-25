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
 * @brief Definitions of the `qemu-cortex-m85` test platform.
 *
 * @details
 * Included by the `os-app-config.h` header of each test application,
 * so that the definitions are visible to the RTOS, to the port, and
 * to the tests. They select the semihosting implementation of the
 * system calls, and the interrupt handler used by the CMSIS RTOS
 * validator; on QEMU, they also relax a check of the high resolution
 * clock.
 */

#ifndef PLATFORM_QEMU_CORTEX_M85_PLATFORM_H_
#define PLATFORM_QEMU_CORTEX_M85_PLATFORM_H_

// ----------------------------------------------------------------------------

/**
 * @brief The name of the interrupt handler of the CMSIS RTOS validator.
 *
 * @details
 * The validator tests the interrupt handling by setting IRQ 0 pending with
 * `NVIC_SetPendingIRQ()`, and defines its handler under this name. It is
 * mapped to `WDT_IRQHandler`, the watchdog interrupt of the generic Arm
 * Cortex-M devices emulated by QEMU, which is IRQ 0.
 */
#define ARM_CMSIS_VALIDATOR_IRQHandler WDT_IRQHandler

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

/**
 * @brief Report the backward steps of the high resolution clock,
 * instead of failing.
 *
 * @details
 * QEMU raises the SysTick pending flag some time after the counter
 * reloaded, so a read in between cannot detect the wrap, and the high
 * resolution clock steps back. The `unit-cpp-api` test (`clocks.cpp`)
 * reports these steps, and the largest one, instead of failing; it
 * defaults to 0 on the other platforms.
 */
#define OS_TEST_HRCLOCK_BACKWARDS_REPORT_ONLY 1

// ----------------------------------------------------------------------------

#endif /* PLATFORM_QEMU_CORTEX_M85_PLATFORM_H_ */

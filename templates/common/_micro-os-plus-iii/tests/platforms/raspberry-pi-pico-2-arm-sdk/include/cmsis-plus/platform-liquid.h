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
 * @brief Definitions of the `raspberry-pi-pico-2-arm-sdk` test platform.
 *
 * @details
 * Included by the `os-app-config.h` header of each test application,
 * so that the definitions are visible to the RTOS, to the port, and
 * to the tests. They select the semihosting implementation of the
 * system calls, and the interrupt handler used by the CMSIS RTOS
 * validator.
 */

#ifndef PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_PLATFORM_H_
#define PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_PLATFORM_H_

// ----------------------------------------------------------------------------

/**
 * @brief The name of the interrupt handler of the CMSIS RTOS validator.
 *
 * @details
 * The validator tests the interrupt handling by setting IRQ 0 pending with
 * `NVIC_SetPendingIRQ()`, and defines its handler under this name. It is
 * mapped to `TIMER0_IRQ_0_Handler`, the handler of `TIMER0_IRQ_0`, which
 * is IRQ 0. The SDK vector table refers to it as `isr_irq0`, renamed to
 * `TIMER0_IRQ_0_Handler` by `cmsis/rename_exceptions.h`.
 */
#define ARM_CMSIS_VALIDATOR_IRQHandler TIMER0_IRQ_0_Handler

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

#endif /* PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_PLATFORM_H_ */

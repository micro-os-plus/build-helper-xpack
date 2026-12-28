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
 * @brief The CMSIS device header of the RP2350.
 *
 * @details
 * Included as `<cmsis_device.h>` by the RTOS, by the Cortex-M port, and
 * by the platform sources. On this platform the device is defined by the
 * Pico SDK, which selects the chip (`PICO_RP2350`, from `pico_platform`)
 * and provides the CMSIS-Core headers (`cmsis_core`); the device package
 * of µOS++ IIIe is not used.
 */

#ifndef PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_CMSIS_DEVICE_H_
#define PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_CMSIS_DEVICE_H_

// ----------------------------------------------------------------------------

// The Arm cores of the RP2350 (the M-profile test excludes the RISC-V
// cores).
#if defined(PICO_RP2350) && PICO_RP2350 && defined(__ARM_ARCH_PROFILE) \
    && (__ARM_ARCH_PROFILE == 'M')

// ----------------------------------------------------------------------------

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
#if defined(__cplusplus)
#pragma GCC diagnostic ignored "-Wold-style-cast"
#else
#pragma GCC diagnostic ignored "-Wnested-externs"
#pragma GCC diagnostic ignored "-Wredundant-decls"
#pragma GCC diagnostic ignored "-Wold-style-definition"
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
#endif // defined(__cplusplus)
#endif // defined(__GNUC__)

#if defined(__clang__) // Clang only.
// Nothing specific to Clang.
#elif defined(__GNUC__) // GCC only, since Clang is handled above.
#pragma GCC diagnostic ignored "-Warith-conversion"
#if defined(__cplusplus)
#pragma GCC diagnostic ignored "-Wuseless-cast"
#pragma GCC diagnostic ignored "-Wvolatile"
#endif // defined(__cplusplus)
#endif // defined(__clang__)

#include "RP2350.h"

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

#else
#error "Only the Arm cores of the RP2350 are supported by this platform"
#endif // defined(PICO_RP2350) && PICO_RP2350 && ...

// ----------------------------------------------------------------------------

#endif // PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_CMSIS_DEVICE_H_

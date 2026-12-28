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
 * @brief The CMSIS device header of the STM32H533.
 *
 * @details
 * Included as `<cmsis_device.h>` by the RTOS, by the Cortex-M port, and
 * by the platform sources. It includes `stm32h5xx.h`, from the
 * `device-stm32h533ret6-cubemx` package, which selects the definitions
 * of the device from `STM32H533xx`, defined by the package. The
 * `device-stm32h533ret6-cubemx-drivers` library of the package also defines
 * `USE_HAL_DRIVER`, so the HAL headers are included too.
 *
 * The warnings that the vendor headers raise with the warning options of
 * the tests are silenced while they are parsed.
 */

#ifndef DEVICE_STM32H533RE_CUBEMX_STARTUP_CMSIS_DEVICE_H_
#define DEVICE_STM32H533RE_CUBEMX_STARTUP_CMSIS_DEVICE_H_

// ----------------------------------------------------------------------------

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
// The structures defined by the CubeMX HAL headers are padded.
#pragma GCC diagnostic ignored "-Wpadded"
#if defined(__cplusplus)
#pragma GCC diagnostic ignored "-Wold-style-cast"
#else
#pragma GCC diagnostic ignored "-Wnested-externs"
#pragma GCC diagnostic ignored "-Wredundant-decls"
#endif // defined(__cplusplus)
#endif // defined(__GNUC__)

#if defined(__clang__) // Clang only.
// Clang has neither `-Warith-conversion` nor `-Wuseless-cast`.
#elif defined(__GNUC__) // GCC only, since Clang is handled above.
// The CMSIS `mpu_armv8.h` shifts an `int` in an unsigned expression.
#pragma GCC diagnostic ignored "-Warith-conversion"
#if defined(__cplusplus)
#pragma GCC diagnostic ignored "-Wuseless-cast"
#pragma GCC diagnostic ignored "-Wvolatile"
#endif // defined(__cplusplus)
#endif // defined(__clang__)

#include "stm32h5xx.h"

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

#endif // DEVICE_STM32H533RE_CUBEMX_STARTUP_CMSIS_DEVICE_H_

// ----------------------------------------------------------------------------

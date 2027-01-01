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
 * @brief The CMSIS device header of the STM32H745, for the Cortex-M7 core.
 *
 * @details
 * Included as `<cmsis_device.h>` by the RTOS, by the Cortex-M port, and
 * by the platform sources. It includes `stm32h7xx.h`, from the
 * `device-stm32h745zit6-cubemx` package, which selects the definitions
 * of the device from `STM32H745xx` and `CORE_CM7`, defined by the
 * package. The `device-stm32h745zit6-cubemx-drivers` library of the package also defines
 * `USE_HAL_DRIVER`, so the HAL headers are included too.
 *
 * The warnings that the vendor headers raise with the warning options of
 * the tests are silenced while they are parsed.
 */

#ifndef DEVICE_STM32H745ZI_CM7_CUBEMX_STARTUP_CMSIS_DEVICE_H_
#define DEVICE_STM32H745ZI_CM7_CUBEMX_STARTUP_CMSIS_DEVICE_H_

// ----------------------------------------------------------------------------

#pragma GCC diagnostic push
// The structures defined by the CubeMX HAL headers are padded.
#pragma GCC diagnostic ignored "-Wpadded"
// The H7 HAL headers test macros which may not be defined, such as
// `USE_FLASH_ECC`.
#pragma GCC diagnostic ignored "-Wundef"
// The CMSIS cache functions of the Cortex-M7 mix signed and unsigned values.
#pragma GCC diagnostic ignored "-Wsign-conversion"
#if defined(__cplusplus)
#pragma GCC diagnostic ignored "-Wuseless-cast"
#pragma GCC diagnostic ignored "-Wvolatile"
#else
#pragma GCC diagnostic ignored "-Wnested-externs"
#pragma GCC diagnostic ignored "-Wredundant-decls"
#endif

#include "stm32h7xx.h"

#pragma GCC diagnostic pop

// ----------------------------------------------------------------------------

#endif // DEVICE_STM32H745ZI_CM7_CUBEMX_STARTUP_CMSIS_DEVICE_H_

// ----------------------------------------------------------------------------

/*
 * DO NOT EDIT! Automatically generated from template file:
 * {{fromFilePath}}
 *
 * This file is part of the µOS++ project (https://micro-os-plus.github.io/).
 * Copyright (c) 2025-{{currentYear}} Liviu Ionescu. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose is hereby granted, under the terms of the MIT license.
 *
 * If a copy of the license was not distributed with this file, it can be
 * obtained from https://opensource.org/licenses/mit.
 */

/**
 * @file
 * @brief The configuration of SEGGER SystemView, for the instrumentation
 *  tests.
 *
 * @details
 * The SEGGER SystemView library includes this header by name, instead of
 * its default configuration; the names are sent to the host, to identify
 * the recording.
 */

#ifndef SEGGER_SYSVIEW_CONF_H
#define SEGGER_SYSVIEW_CONF_H

// ----------------------------------------------------------------------------

/**
 * @brief The name of the application, shown by SystemView.
 *
 * @details
 * It identifies the test in the SystemView recordings.
 */
#define SEGGER_SYSVIEW_APP_NAME "Test Application"

/**
 * @brief The name of the operating system, shown by SystemView.
 *
 * @details
 * It must be a simple name, since it may be part of a file name.
 */
#define SEGGER_SYSVIEW_OS_NAME "micro-os-plus-iii"

/**
 * @brief The name of the device, shown by SystemView.
 *
 * @details
 * The MCU of the NUCLEO-F411RE board.
 */
#define SEGGER_SYSVIEW_DEVICE_NAME "STM32F411RE"

/**
 * @brief The name of the core, shown by SystemView.
 *
 * @details
 * The core of the STM32F411RE.
 */
#define SEGGER_SYSVIEW_CORE_NAME "Cortex-M4"

/**
 * @brief The size of the RTT buffer of the SystemView events, in bytes.
 *
 * @details
 * It must be a power of 2; when there are very many events and the
 * buffer overflows, increase it.
 */
#define SEGGER_SYSVIEW_RTT_BUFFER_SIZE (1024 * 2)

// ----------------------------------------------------------------------------

#endif // SEGGER_SYSVIEW_CONF_H

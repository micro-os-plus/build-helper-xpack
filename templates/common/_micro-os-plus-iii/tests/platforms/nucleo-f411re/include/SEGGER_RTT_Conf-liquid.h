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
 * @brief The configuration of SEGGER RTT, for the instrumentation tests.
 *
 * @details
 * The SEGGER RTT library includes this header by name, instead of its
 * default configuration; only the definitions that differ from the
 * defaults are set here.
 */

#ifndef SEGGER_RTT_CONF_H
#define SEGGER_RTT_CONF_H

// ----------------------------------------------------------------------------

/**
 * @brief The highest interrupt priority masked by the RTT locks.
 *
 * @details
 * It matches the µOS++ critical sections of the instrumentation test
 * (`OS_INTEGER_RTOS_CRITICAL_SECTION_INTERRUPT_PRIORITY` 4, shifted into
 * the four priority bits of the STM32F4), so that RTT may be used from
 * the interrupt handlers which may call the RTOS.
 */
#define SEGGER_RTT_MAX_INTERRUPT_PRIORITY (0x40)

// ----------------------------------------------------------------------------

#endif // SEGGER_RTT_CONF_H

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
 * @brief The declaration of the USART used by the `usart` test.
 *
 * @details
 * The `usart` test includes this header by name. The header is C++ only.
 */

#ifndef PLATFORM_QEMU_CORTEX_M55_TEST_USART_H_
#define PLATFORM_QEMU_CORTEX_M55_TEST_USART_H_

// ----------------------------------------------------------------------------

#include "qemu-cortex-m55/usart.h"

// ----------------------------------------------------------------------------

/**
 * @brief The USART used by the `usart` test.
 *
 * @details
 * It is the first UART of the emulated board (`UART0`), driven by the
 * `platform::usart` driver.
 */
using test_usart = platform::usart;

// ----------------------------------------------------------------------------

#endif // PLATFORM_QEMU_CORTEX_M55_TEST_USART_H_

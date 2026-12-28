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
 * @brief The declaration of the USART used by the `tiny-usart` test.
 *
 * @details
 * The `tiny-usart` test includes this header by name. The header is C++
 * only.
 */

#ifndef PLATFORM_NUCLEO_H533RE_CUBEMX_STARTUP_TEST_TINY_USART_H_
#define PLATFORM_NUCLEO_H533RE_CUBEMX_STARTUP_TEST_TINY_USART_H_

// ----------------------------------------------------------------------------

#include "nucleo-h533re-cubemx-startup/tiny-usart.h"

// ----------------------------------------------------------------------------

/**
 * @brief The USART used by the `tiny-usart` test.
 *
 * @details
 * It is the second USART of the STM32H533 (`USART2`), routed on the board
 * to the virtual COM port of the on-board ST-LINK (PA2 for the
 * transmitter), driven by the `platform::tiny_usart` driver.
 */
using test_usart = platform::tiny_usart;

// ----------------------------------------------------------------------------

#endif // PLATFORM_NUCLEO_H533RE_CUBEMX_STARTUP_TEST_TINY_USART_H_

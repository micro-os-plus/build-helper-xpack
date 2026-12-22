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

#ifndef PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_TEST_TINY_USART_H_
#define PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_TEST_TINY_USART_H_

// ----------------------------------------------------------------------------

#include "raspberry-pi-pico-2-arm-sdk/tiny-usart.h"

// ----------------------------------------------------------------------------

/**
 * @brief The USART used by the `tiny-usart` test.
 *
 * @details
 * It is the first UART of the RP2350 (`UART0`), routed to the serial
 * port of the Raspberry Pi Debug Probe (GPIO0 for the transmitter),
 * driven by the `platform::tiny_usart` driver.
 */
using test_usart = platform::tiny_usart;

// ----------------------------------------------------------------------------

#endif // PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_TEST_TINY_USART_H_

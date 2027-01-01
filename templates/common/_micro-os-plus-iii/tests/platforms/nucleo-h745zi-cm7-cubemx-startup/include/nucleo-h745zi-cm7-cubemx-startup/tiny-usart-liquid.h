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
 * @brief The minimal USART driver of the Nucleo-H745ZI-Q,
 * for the Cortex-M7 core.
 *
 * @details
 * Declares and defines the `platform::tiny_usart` class, used by
 * `test-tiny-usart.h`, on the COM port functions of the board support
 * package (BSP) and on the UART driver of the STM32 HAL. All the
 * definitions are inline, so the tests that do not use the USART are not
 * affected. The header is C++ only.
 */

#ifndef PLATFORM_NUCLEO_H745ZI_CM7_CUBEMX_STARTUP_TINY_USART_H_
#define PLATFORM_NUCLEO_H745ZI_CM7_CUBEMX_STARTUP_TINY_USART_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

// ----------------------------------------------------------------------------

// The CMSIS/HAL headers included below use C-style casts and, in the CMSIS
// core inline functions, casts that are useless in C but not in C++; silence
// them for this header, including the expansions of the macros.
#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wold-style-cast"
// The structures of the BSP header are padded.
#pragma GCC diagnostic ignored "-Wpadded"
#endif // defined(__GNUC__)

#if defined(__GNUC__) && !defined(__clang__) // GCC only.
#pragma GCC diagnostic ignored "-Wuseless-cast"
#pragma GCC diagnostic ignored "-Wvolatile"
#endif // defined(__GNUC__) && !defined(__clang__)

#include <main.h>
#include <stm32h7xx_nucleo.h>

#include <cstddef>
#include <cstdint>

// ----------------------------------------------------------------------------

namespace platform
{
  /**
   * @brief Driver of the third USART (`USART3`) of the STM32H745.
   *
   * @details
   * The USART is clocked from the APB1 clock (PCLK1); the HAL computes the
   * divisor from its frequency.
   *
   * It always uses 8 data bits, no parity, one stop bit, and no flow
   * control. The transmitter uses PD8, which the Nucleo-H745ZI-Q routes to
   * the virtual COM port of the on-board ST-LINK, with no wiring needed.
   * The driver can only transmit, by polling; it uses no interrupts, no
   * DMA, and no buffers.
   *
   * The two cores share the USART, and the driver does not arbitrate the
   * access; only one of them may use it.
   */
  class tiny_usart
  {
  public:
    /**
     * @brief Construct the driver.
     *
     * @details
     * The constructor does not access the hardware.
     */
    tiny_usart () = default;

    /**
     * @brief Deleted copy constructor.
     *
     * @details
     * The driver represents a unique hardware resource.
     */
    tiny_usart (const tiny_usart&) = delete;

    /**
     * @brief Deleted copy assignment.
     *
     * @details
     * The driver represents a unique hardware resource.
     *
     * @return Not applicable.
     */
    tiny_usart&
    operator= (const tiny_usart&)
        = delete;

    /**
     * @brief Destroy the driver.
     *
     * @details
     * The destructor leaves the USART unchanged.
     */
    ~tiny_usart () = default;

    /**
     * @brief Open the USART.
     *
     * @details
     * It calls `BSP_COM_Init()`, which enables the clocks, routes the pins to
     * the USART, and programs the baud rate. The generated code calls it too,
     * but only on the Cortex-M7 core.
     *
     * @param baud_rate The baud rate.
     */
    void
    open (std::uint32_t baud_rate = 115200U);

    /**
     * @brief Write bytes, waiting until all of them were sent.
     *
     * @details
     * It calls `HAL_UART_Transmit()`, which polls the USART, and returns after
     * the last character was transmitted. The USART must be open.
     *
     * @param data The bytes to write.
     * @param size The number of bytes.
     */
    void
    write (const void* data, std::size_t size);

    /**
     * @brief Close the USART.
     *
     * @details
     * It calls `BSP_COM_DeInit()`, which disables the USART and its clock, and
     * returns the pins to their reset function.
     */
    void
    close (void);
  };

  // --------------------------------------------------------------------------

  /**
   * @details
   * The format is 8 data bits, no parity, one stop bit, and no flow control.
   * As in the generated code, a failure is fatal.
   */
  inline void
  tiny_usart::open (std::uint32_t baud_rate)
  {
    COM_InitTypeDef init = {};
    init.BaudRate = baud_rate;
    init.WordLength = COM_WORDLENGTH_8B;
    init.StopBits = COM_STOPBITS_1;
    init.Parity = COM_PARITY_NONE;
    init.HwFlowCtl = COM_HWCONTROL_NONE;

    if (BSP_COM_Init (COM1, &init) != BSP_ERROR_NONE)
      {
        Error_Handler ();
      }
  }

  /**
   * @details
   * The size of a HAL transfer has only 16 bits, so the larger buffers are
   * sent in several transfers. With `HAL_MAX_DELAY`, the HAL does not use its
   * tick for timeouts.
   */
  inline void
  tiny_usart::write (const void* data, std::size_t size)
  {
    const std::uint8_t* p = static_cast<const std::uint8_t*> (data);

    while (size > 0U)
      {
        std::uint16_t count
            = static_cast<std::uint16_t> ((size > 0xFFFFU) ? 0xFFFFU : size);
        if (HAL_UART_Transmit (&hcom_uart[COM1], p, count, HAL_MAX_DELAY)
            != HAL_OK)
          {
            Error_Handler ();
          }
        p += count;
        size -= count;
      }
  }

  /**
   * @details
   * There is nothing to wait for, since `write()` returns after the last
   * character was transmitted.
   */
  inline void
  tiny_usart::close (void)
  {
    static_cast<void> (BSP_COM_DeInit (COM1));
  }
} // namespace platform

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // PLATFORM_NUCLEO_H745ZI_CM7_CUBEMX_STARTUP_TINY_USART_H_

// ----------------------------------------------------------------------------

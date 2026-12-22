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
 * @brief The minimal USART driver of the Raspberry Pi Pico 2, on the SDK.
 *
 * @details
 * Declares and defines the `platform::tiny_usart` class, used by
 * `test-tiny-usart.h`, on the UART and GPIO drivers of the Pico SDK
 * (`hardware_uart` and `hardware_gpio`). All the definitions are inline,
 * so the tests that do not use the USART are not affected. The header is
 * C++ only.
 */

#ifndef PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_TINY_USART_H_
#define PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_TINY_USART_H_

// ----------------------------------------------------------------------------

// This is a C++ only header (the driver is a class, not a C API); do not
// include it from C translation units.
#if defined(__cplusplus)

// ----------------------------------------------------------------------------

#include <hardware/gpio.h>
#include <hardware/uart.h>

#include <cstddef>
#include <cstdint>

// ----------------------------------------------------------------------------

namespace platform
{
  /**
   * @brief Driver of the first UART (`UART0`) of the RP2350.
   *
   * @details
   * The UART is the Arm PrimeCell PL011, clocked from `clk_peri`, which
   * the system clock driver sets to the frequency of `clk_sys`. The Pico SDK
   * drivers compute the divisors.
   * It always uses 8 data bits, no parity, one stop bit, and no flow
   * control. The transmitter uses GPIO0, which the Raspberry Pi Pico 2 routes
   * to
   * the UART of the Raspberry Pi Debug Probe, when the two are wired
   * together. The driver can only transmit, by polling; it uses no
   * interrupts, no DMA, and no buffers.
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
     * The destructor leaves the UART unchanged.
     */
    ~tiny_usart () = default;

    /**
     * @brief Open the UART.
     *
     * @details
     * It calls `uart_init()`, which releases the UART from reset and
     * programs the divisors from the frequency of `clk_peri`, then routes
     * GPIO0 to the UART.
     *
     * @param baud_rate The baud rate.
     */
    void
    open (std::uint32_t baud_rate = 115200U);

    /**
     * @brief Write bytes, waiting until all of them were accepted.
     *
     * @details
     * It calls `uart_write_blocking()`, which waits for room in the FIFO. The
     * UART must be open.
     *
     * @param data The bytes to write.
     * @param size The number of bytes.
     */
    void
    write (const void* data, std::size_t size);

    /**
     * @brief Close the UART.
     *
     * @details
     * It waits until all the characters were transmitted, then returns GPIO0 to
     * its
     * reset function and the UART to reset.
     */
    void
    close (void);

  private:
    /**
     * @brief Get the instance of the UART.
     *
     * @details
     * The `uart0` macro of the Pico SDK expands to a C-style cast, which
     * is silenced for the definitions below.
     *
     * @return The pointer to the UART instance.
     */
    static uart_inst_t*
    uart_instance (void);

    /**
     * @brief The GPIO pin of the transmitter (`UART0 TX`).
     */
    static constexpr unsigned int tx_pin = 0U;
  };

  // --------------------------------------------------------------------------

// The UART0, IO_BANK0, PADS_BANK0, and RESETS macros of the CMSIS header, and
// the `uart0` macro of the Pico SDK, expand to C-style casts; silence the
// resulting warning at each expansion site below.
#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wold-style-cast"
#endif // defined(__GNUC__)

  /**
   * @details
   * The instance is `UART0`, which the debug probe serves.
   */
  inline uart_inst_t*
  tiny_usart::uart_instance (void)
  {
    return uart0;
  }

  /**
   * @details
   * `uart_init()` leaves the format at 8N1 and enables the FIFOs.
   */
  inline void
  tiny_usart::open (std::uint32_t baud_rate)
  {
    uart_init (uart_instance (), baud_rate);
    gpio_set_function (tx_pin, GPIO_FUNC_UART);
  }

  /**
   * @details
   * The function blocks only while the FIFO is full.
   */
  inline void
  tiny_usart::write (const void* data, std::size_t size)
  {
    uart_write_blocking (uart_instance (),
                         static_cast<const std::uint8_t*> (data), size);
  }

  /**
   * @details
   * The characters already accepted are transmitted before the UART is
   * reset.
   */
  inline void
  tiny_usart::close (void)
  {
    uart_tx_wait_blocking (uart_instance ());
    gpio_set_function (tx_pin, GPIO_FUNC_NULL);
    uart_deinit (uart_instance ());
  }

#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)
} // namespace platform

// ----------------------------------------------------------------------------

#endif // defined(__cplusplus)

// ----------------------------------------------------------------------------

#endif // PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK_TINY_USART_H_

// ----------------------------------------------------------------------------

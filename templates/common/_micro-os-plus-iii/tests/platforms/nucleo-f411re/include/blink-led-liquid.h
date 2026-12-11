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
 * @brief The declaration of the LED used by the `blinky` test.
 *
 * @details
 * The `blinky` test includes this header by name; it runs only on this
 * platform. The header is C++ only, and all the definitions are inline.
 */

#ifndef PLATFORM_NUCLEO_F411RE_BLINK_LED_H_
#define PLATFORM_NUCLEO_F411RE_BLINK_LED_H_

// ----------------------------------------------------------------------------

#include "nucleo-f411re/led-green.h"

// ----------------------------------------------------------------------------

/**
 * @brief The LED used by the `blinky` test.
 *
 * @details
 * It is the green LED of the board (`LD2`, PA5), driven by the
 * `platform::led_green` driver, which uses only the CMSIS registers.
 */
class blink_led
{
public:
  /**
   * @brief Construct the object.
   *
   * @details
   * It does not access the hardware; the pin is configured later, by
   * power_up().
   *
   * @par Parameters
   *  None.
   */
  blink_led () = default;

  /**
   * @brief Destruct the object.
   *
   * @details
   * It does not access the hardware; the pin is released by
   * power_down().
   */
  ~blink_led () = default;

  /**
   * @brief Configure the pin and turn the LED on.
   *
   * @details
   * It calls `platform::led_green::power_up()`, then
   * `platform::led_green::turn_on()`.
   *
   * @par Parameters
   *  None.
   * @par Returns
   *  Nothing.
   */
  void
  power_up (void)
  {
    led_.power_up ();
    led_.turn_on ();
  }

  /**
   * @brief Toggle the LED.
   *
   * @details
   * It calls `platform::led_green::toggle()`, so an LED that is on is
   * turned off, and an LED that is off is turned on.
   *
   * @par Parameters
   *  None.
   * @par Returns
   *  Nothing.
   */
  void
  blink (void)
  {
    led_.toggle ();
  }

  /**
   * @brief Turn the LED off and release the pin.
   *
   * @details
   * It calls `platform::led_green::turn_off()`, then
   * `platform::led_green::power_down()`, which returns the pin to the
   * analog mode.
   *
   * @par Parameters
   *  None.
   * @par Returns
   *  Nothing.
   */
  void
  power_down (void)
  {
    led_.turn_off ();
    led_.power_down ();
  }

private:
  /**
   * @brief The driver of the LED.
   *
   * @details
   * The driver of the green LED of the board, constructed together with
   * this object.
   */
  platform::led_green led_;
};

// ----------------------------------------------------------------------------

#endif // PLATFORM_NUCLEO_F411RE_BLINK_LED_H_

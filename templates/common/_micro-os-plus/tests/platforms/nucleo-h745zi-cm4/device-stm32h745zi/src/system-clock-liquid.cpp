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

// ----------------------------------------------------------------------------

#include "micro-os-plus/device.h"

// ----------------------------------------------------------------------------

// The RCC/FLASH/PWR macros below expand to C-style pointer casts (e.g.
// `((RCC_TypeDef*) RCC_BASE)`); silence the resulting warning at each
// expansion site below, since micro-os-plus/device.h only covers casts
// made while parsing stm32h7xx.h itself, not macro uses here.
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wold-style-cast"
#endif // defined(__GNUC__)

namespace device
{
  // Nominal frequency of the clock the onboard ST-Link feeds into
  // PH0/OSC_IN (HSE, external clock, bypass mode).
  static constexpr std::uint32_t hse_hz = 8'000'000;

  // Nominal frequencies of the internal oscillators (HSI before its
  // divider, CSI).
  static constexpr std::uint32_t hsi_hz = 64'000'000;
  static constexpr std::uint32_t csi_hz = 4'000'000;

  std::uint32_t
  system_clock::initialise (void)
  {
    // The Cortex-M7 core configures the supply, the voltage scaling, the
    // oscillators, the PLLs, and the bus dividers, which are shared by
    // both cores, and only then releases the Cortex-M4 core; there is
    // nothing to configure here, only to read back.
    return clock_get_frequency_hz ();
  }

  std::uint32_t
  system_clock::clock_get_frequency_hz (void)
  {
    std::uint32_t source_hz = 0;

    switch (RCC->CFGR & RCC_CFGR_SWS_Msk)
      {
      case RCC_CFGR_SWS_HSI:
        source_hz
            = hsi_hz >> ((RCC->CR & RCC_CR_HSIDIV_Msk) >> RCC_CR_HSIDIV_Pos);
        break;

      case RCC_CFGR_SWS_CSI:
        source_hz = csi_hz;
        break;

      case RCC_CFGR_SWS_HSE:
        source_hz = hse_hz;
        break;

      case RCC_CFGR_SWS_PLL1:
        {
          // Assumes PLL1 is fed from HSE, as programmed by the
          // Cortex-M7 core.
          std::uint32_t m = (RCC->PLLCKSELR & RCC_PLLCKSELR_DIVM1_Msk)
                            >> RCC_PLLCKSELR_DIVM1_Pos;
          std::uint32_t n
              = ((RCC->PLL1DIVR & RCC_PLL1DIVR_N1_Msk) >> RCC_PLL1DIVR_N1_Pos)
                + 1;
          std::uint32_t p
              = ((RCC->PLL1DIVR & RCC_PLL1DIVR_P1_Msk) >> RCC_PLL1DIVR_P1_Pos)
                + 1;
          source_hz = ((hse_hz / m) * n) / p;
        }
        break;

      default:
        break;
      }

    // D1CPRE: 0xxx = not divided; 1000..1111 = divided by 2, 4, 8, 16,
    // 64, 128, 256, 512.
    static constexpr std::uint32_t div_shift[8] = { 1, 2, 3, 4, 6, 7, 8, 9 };
    std::uint32_t cpre
        = (RCC->D1CFGR & RCC_D1CFGR_D1CPRE_Msk) >> RCC_D1CFGR_D1CPRE_Pos;
    std::uint32_t sysclk_hz
        = (cpre & 0x8) ? (source_hz >> div_shift[cpre & 0x7]) : source_hz;

    // HPRE has the same encoding.
    std::uint32_t hpre
        = (RCC->D1CFGR & RCC_D1CFGR_HPRE_Msk) >> RCC_D1CFGR_HPRE_Pos;

    // The AHB clock, which is the clock of the Cortex-M4 core.
    return (hpre & 0x8) ? (sysclk_hz >> div_shift[hpre & 0x7]) : sysclk_hz;
  }

} // namespace device

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif // defined(__GNUC__)

// ----------------------------------------------------------------------------

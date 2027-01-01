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

/*
 * The STM32H533RE memory map, from `STM32H533xx_FLASH.ld` of the
 * `device-stm32h533ret6-cubemx` package: the 512 KB of flash, and the
 * 272 KB of contiguous SRAM.
 *
 * The sections are defined by the Cortex-M architecture package.
 */

MEMORY
{
    RAM (xrw)   : ORIGIN = 0x20000000, LENGTH = 272K
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
}

/* The interrupt vectors are at the start of the flash. */
REGION_ALIAS ("VECTORS", FLASH)

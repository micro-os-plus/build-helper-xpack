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

/*
 * The symbols required by the µOS++ IIIe startup, defined from those of
 * the Pico SDK linker script (`memmap_default.ld`), which defines the
 * memory map and the sections.
 *
 * - `_sidata`, `_sdata`, `_edata`: the `.data` section, which `_start()`
 *   copies from flash (the SDK `crt0` has already copied it once; the
 *   second copy is harmless);
 * - `__bss_start__`, `__bss_end__`: defined by the SDK, with the same
 *   names;
 * - `_Heap_Begin`, `_Heap_Limit`: the free store, from the end of the
 *   `.bss` to the end of the main RAM, as the SDK heap;
 * - `__stack`: defined by the SDK, as the top of SCRATCH_Y;
 * - `_interrupt_vectors`: the vector table, which `Reset_Handler()` writes
 *   to VTOR on the Armv8-M Mainline cores; the SDK names it `__vectors`.
 *
 * The µOS++ IIIe startup uses `_Heap_Limit`..`__stack` as the main
 * stack, which is SCRATCH_X and SCRATCH_Y (8 KB); the SDK reserves them
 * for the stacks of the two cores and for the `.scratch_x` and
 * `.scratch_y` sections, so these sections must stay empty. The
 * `.stack_dummy` section (2 KB, from the `.stack` section of `crt0`)
 * only reserves the size of the SDK stack, and has no content.
 */

_sidata = __etext;
_sdata = __data_start__;
_edata = __data_end__;

_Heap_Begin = __end__;
_Heap_Limit = __HeapLimit;

_interrupt_vectors = __vectors;

ASSERT(SIZEOF(.scratch_x) == 0 && SIZEOF(.scratch_y) == 0,
  "The µOS++ IIIe main stack uses SCRATCH_X and SCRATCH_Y; keep them empty")
ASSERT(__stack == ORIGIN(SCRATCH_Y) + LENGTH(SCRATCH_Y),
  "The main stack must end at the top of SCRATCH_Y")
ASSERT(_Heap_Limit == ORIGIN(SCRATCH_X),
  "The main stack must start at the bottom of SCRATCH_X")

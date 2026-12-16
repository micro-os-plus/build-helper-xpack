# device-stm32f411re

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

This folder defines the STM32F411RET6 device, with the STM32CubeMX generated
code and the HAL, provided by the
`@micro-os-plus/device-stm32f411ret6-cubemx` package.

The result is the CMake interface library
`micro-os-plus::device-stm32f411re` (target
`micro-os-plus-device-stm32f411re-interface`), which defines the
`MICRO_OS_PLUS_DEVICE_STM32F411RE` macro, and links:

- `micro-os-plus::device-stm32f411ret6-cubemx-application`, the CubeMX generated code
  (`cubemx_main()` and the initialisation of the peripherals)
- `micro-os-plus::device-stm32f411ret6-cubemx-drivers`, the HAL drivers, and the CMSIS
  headers

## Include folders

- `include`, with `<cmsis_device.h>`

## Source files

- `src/vectors-stm32f411xe.c` - the interrupt vectors, generated from the
  CMSIS startup templates of the STM32Cube packages, in the `.isr_vector`
  section.
- `src/exception-handlers.cpp` - the `SysTick_Handler()`, which calls
  `os_systick_handler()` and the HAL `HAL_IncTick()`.

## Compiler options

The device library adds some `-Wno-*` options, to silence the warnings in
the STM32CubeMX code, the HAL drivers, and the CMSIS headers. These are
interface options, so they also apply to the RTOS and to the test sources;
they will be limited to the CubeMX sources when the object libraries of the
device package are used.

## Linker scripts

- `linker-scripts/mem.ld` - the memory map (the `FLASH` and `RAM` regions).
- `linker-scripts/sections-flash.ld` - the sections, the same for all the
  STM32 platforms.

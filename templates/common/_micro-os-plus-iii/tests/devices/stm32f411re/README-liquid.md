# devices/stm32f411re

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

This folder defines the STM32F411RET6 device on the CMSIS registers, without
the STM32CubeMX generated code, the HAL, or the BSP. The CMSIS headers are
provided by the `@micro-os-plus/device-stm32f411ret6-cubemx` package, via
the `micro-os-plus::device-stm32f411ret6-cubemx-cmsis` library, which adds
only the include folders and the definitions of the CMSIS headers, not those
of the HAL.

The result is the CMake interface library
`micro-os-plus::iii-device-stm32f411re`, defined in `CMakeLists.txt`,
which is generated from `xcdl-library.jsonc` by the `xcdl-export` action. It is
used by the `nucleo-f411re` platform. It defines the
`MICRO_OS_PLUS_DEVICE_STM32F411RE` macro, and links:

- `micro-os-plus::iii-architecture-cortexm`, the Cortex-M port
- `micro-os-plus::device-stm32f411ret6-cubemx-cmsis`, the CMSIS headers of
  the device package

## Include folders

- `include`, with `<cmsis_device.h>` and `<stm32f411re/system-clock.h>` (the
  `device::system_clock` driver)

## Source files

- `src/vectors-stm32f411xe.c` - the interrupt vectors, generated from the
  CMSIS startup templates of the STM32Cube packages, in the `.isr_vector`
  section.
- `src/exception-handlers.cpp` - the `SysTick_Handler()`, which calls
  `os_systick_handler()`; the HAL is not used, so there is no
  `HAL_IncTick()` call.
- `src/system-clock.cpp` - the `device::system_clock` driver, which brings
  the system clock up to 96 MHz, from the 8 MHz clock of the ST-LINK, in HSE
  bypass mode (the device maximum is 100 MHz).
- `src/system-stm32f411xe.cpp` - it replaces the CubeMX generated
  `system_*.c` file; it defines `SystemCoreClock` (without an initialiser,
  in `.bss`), the `system_clock` instance, and the `SystemInit()` and
  `SystemCoreClockUpdate()` functions, which read the frequency back from
  the clock registers.

## Linker scripts

The memory map is in `linker-scripts/mem.ld`, passed to the linker by the
library `micro-os-plus::iii-device-stm32f411re-linker-memory`.

The sections are in the Cortex-M architecture package. **The order is
important:** the memory map must reach the linker before the sections, so
the platform lists the memory library before the sections library in its
`dependencies` (see "Linker scripts" in the `README.md` of that package).

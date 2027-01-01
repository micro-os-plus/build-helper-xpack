# devices/stm32h533re

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

This folder defines the STM32H533RET6 device on the CMSIS registers, without
the STM32CubeMX generated code, the HAL, or the BSP. The CMSIS headers are
provided by the `@micro-os-plus/device-stm32h533ret6-cubemx` package, via
the `micro-os-plus::device-stm32h533ret6-cubemx-cmsis` library, which adds
only the include folders and the definitions of the CMSIS headers, not those
of the HAL.

The result is the CMake interface library
`micro-os-plus::iii-device-stm32h533re`, defined in `CMakeLists.txt`, which
is generated from `xcdl-library.jsonc` by the `xcdl-export` action. It is
used by the `nucleo-h533re` platform. It defines the
`MICRO_OS_PLUS_DEVICE_STM32H533RE` macro, and links:

- `micro-os-plus::iii-architecture-cortexm`, the Cortex-M port
- `micro-os-plus::device-stm32h533ret6-cubemx-cmsis`, the CMSIS headers of
  the device package

## Include folders

- `include`, with `<cmsis_device.h>` and `<stm32h533re/system-clock.h>` (the
  `device::system_clock` driver)

## Source files

- `src/vectors-stm32h533xx.c` - the interrupt vectors, generated from the
  `startup_stm32h533xx.s` file of the device package (which is not built),
  in the `.isr_vector` section.
- `src/exception-handlers.cpp` - the `SysTick_Handler()`, which calls
  `os_systick_handler()`; the HAL is not used, so there is no
  `HAL_IncTick()` call.
- `src/system-clock.cpp` - the `device::system_clock` driver, which brings
  the system clock up to 250 MHz, the maximum of the device, from the 24 MHz
  X3 crystal.
- `src/system-stm32h533xx.cpp` - it replaces the CubeMX generated
  `system_*.c` file; it defines `SystemCoreClock` (without an initialiser,
  in `.bss`), the `system_clock` instance, and the `SystemInit()` and
  `SystemCoreClockUpdate()` functions, which read the frequency back from
  the clock registers.

## Linker scripts

The memory map is in `linker-scripts/mem.ld`, passed to the linker by the
library `micro-os-plus::iii-device-stm32h533re-linker-memory`. It is from the
`STM32H533xx_FLASH.ld` file of the device package.

The sections are in the Cortex-M architecture package. **The order is
important:** the memory map must reach the linker before the sections, so
the platform lists the memory library before the sections library in its
`dependencies` (see "Linker scripts" in the `README.md` of that package).

# linker-scripts

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

The scripts passed to the linker (by the platform, in its
`cmake/common-options-library.cmake`) are:

- `mem.ld` - the memory map (the `FLASH` and `RAM` regions); it is specific
  to the device.
- `sections-flash.ld` - the sections, the same for all the STM32 platforms,
  derived from the µOS++ Cortex-M linker script: the code and the constants
  are in `FLASH`, the initialised data are copied from `FLASH` to `RAM` by
  the startup code, and the main stack is at the top of `RAM`.

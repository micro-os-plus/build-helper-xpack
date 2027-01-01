# linker-scripts

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

- `mem.ld` - the memory map (the `FLASH` and `RAM` regions, and the
  `VECTORS` region alias); it is specific to the device.

It is passed to the linker by the library
`micro-os-plus::iii-device-stm32h745zi-cm7-cubemx-startup-linker-memory`. The sections, the same
for all the Cortex-M platforms, are passed by
`micro-os-plus::iii-architecture-cortexm-linker-sections`.

**The order is important:** the memory map must reach the linker before the
sections. The platform achieves this by listing the memory library before
the sections library in the `dependencies` of its `xcdl-library.jsonc`.

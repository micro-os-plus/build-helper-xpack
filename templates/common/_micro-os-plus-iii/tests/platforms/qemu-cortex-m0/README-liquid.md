# platforms/qemu-cortex-m0

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

Support files for building the Cortex-M0 tests to run on the QEMU
`mps2-an385` emulated board, with the `cortex-m3` CPU.

QEMU does not emulate the Cortex-M0, so the tests, compiled for the
Cortex-M0 (Armv6-M), run on the Cortex-M3 of the `mps2-an385` board, which
executes the Armv6-M instructions.

The device definitions (the interrupt vectors, `<cmsis_device.h>`, and the
linker scripts) are in the
`@micro-os-plus/micro-os-plus-iii-devices-qemu-cortexm` package (CMake
target `micro-os-plus::iii-device-qemu-cortexm`).

The code is compiled with `-mcpu=cortex-m0` and `-mfloat-abi=soft`.

## Prerequisites

- QEMU (`qemu-system-arm`, from `@xpack-dev-tools/qemu-arm`, installed by
  `xpm`)

## CMake library

The platform is the CMake interface library
`micro-os-plus::iii-platform-qemu-cortex-m0`, defined in `CMakeLists.txt`,
which is generated from `xcdl-library.jsonc` by the `xcdl-export` action; the
tests link it by its generic name, `micro-os-plus::platform`, defined in
`cmake/libraries-aliases.cmake`. It has no sources of its own.

To shorten the builds, the sources of the device and of the architecture are
also available as an objects library, compiled only once,
`micro-os-plus::iii-platform-qemu-cortex-m0-objects-library`, with the generic
name `micro-os-plus::platform-objects-library`. It is compiled with the common
`<cmsis-plus/os-app-config.h>`, so the tests which have their own
(`mutex-stress` and `cmsis-os-validator`) link `micro-os-plus::platform`.

It defines two macros:

- `MICRO_OS_PLUS_PLATFORM_QEMU_CORTEX_M0`, which identifies the platform
- `MICRO_OS_PLUS_DEVICE_QEMU_CORTEX_M0`, which selects the device in
  `<cmsis_device.h>`

It links `micro-os-plus::iii-device-qemu-cortexm`, the device, which also
brings `micro-os-plus::iii-architecture-cortexm`, the Cortex-M port.

The compiler and linker options of the tests, including the linker scripts,
are set in `cmake/common-options-library.cmake`; the folder of the linker
scripts, and the name of the memory map script, are set in
`cmake/definitions.cmake`.

## Include folders

The folders passed to the compiler are:

- `include`, with `<cmsis-plus/os-app-config.h>`,
  `<cmsis-plus/platform.h>`,
  `<micro-os-plus/micro-test-plus-defines.h>`, and the headers used only by
  the optional tests:
  - the blinky test, `<blink-led.h>` and `<qemu-cortex-m0/led-green.h>` (the
    `platform::led_green` driver of the first LED of the board, `USERLED0`,
    at 0x4002_8000)
  - the tiny-usart test, `<test-tiny-usart.h>` and `<qemu-cortex-m0/tiny-usart.h>` (the
    `platform::tiny_usart` driver of the first UART of the board, `UART0`, at
    0x4000_4000)

## Source files

None; the platform has no source files of its own.

## Memory range

The tests are built for the following memory range:

- FLASH: 0x0000_0000-0x003F_FFFF (4 MB)
- RAM: 0x2000_0000-0x203F_FFFF (4 MB)
- stack: 0x2040_0000 (top of `RAM`)

The main stack (3 KB) is at the top of `RAM`; the free store is between the
end of the static data and the main stack.

The memory map is in `linker-scripts/mem-mps2-an385.ld`, and the sections
are in `linker-scripts/sections-flash.ld`, both in the device package.

## QEMU invocation

The tests are run by CTest, with `add_qemu_test()`
(`cmake/common-functions.cmake`); the arguments are in
`cmake/artefacts.cmake`. To run a test manually, from the `tests` folder, pass
the ELF file and the arguments:

```sh
qemu-system-arm --machine mps2-an385 --cpu cortex-m3 --kernel build/<configuration>/unit-cpp-api-test.elf --nographic -d unimp,guest_errors --semihosting-config enable=on,target=native,arg=unit-cpp-api-test -D build/<configuration>/unit-cpp-api-test-qemu.log
```

For a debug session, start QEMU as a GDB server, halted, by passing both
`-s` and `-S`:

```sh
qemu-system-arm --machine mps2-an385 --cpu cortex-m3 --kernel build/<configuration>/unit-cpp-api-test.elf --nographic -d unimp,guest_errors --semihosting-config enable=on,target=native,arg=unit-cpp-api-test -s -S
```

## Blinky test

The blinky test (`blinky-test`) is disabled by default; to enable it,
configure the build with `-D XPACK_ENABLE_BLINKY_TEST=ON`.

QEMU does not display the LED. The test is run with
`-trace led_change_intensity`, so that QEMU writes each change of an LED to
`blinky-test-qemu.log`; then `blinky-test-led` counts the changes of the LED
(`cmake/check-led-changes.cmake`).

## USART test

The `tiny-usart` test (`tiny-usart-test`) is disabled by default; to enable it,
configure the build with `-D XPACK_ENABLE_TINY_USART_TEST=ON`.

The test sends a few lines of text through `UART0`, with the minimal
`platform::tiny_usart` driver (`open()`, `write()`, and `close()`, by polling, for
the Arm CMSDK APB UART emulated by QEMU). The test is run with
`-monitor none -chardev stdio,id=uart0,logfile=tiny-usart-test-serial.log -serial
chardev:uart0`, so that QEMU writes the characters sent to `UART0` both to
the terminal and to a file (the monitor is disabled, since `--nographic`
already connects it to the terminal); then `tiny-usart-test-output` compares the
file with `expected-output.txt` of the test sources
(`cmake/check-file-content.cmake`).

The driver uses no interrupts, no DMA, and no buffers, and cannot receive.

## Links

- [QEMU Arm](https://www.qemu.org/docs/master/system/target-arm.html)
- [Arm MPS2 and MPS3 boards](https://www.qemu.org/docs/master/system/arm/mps2.html)

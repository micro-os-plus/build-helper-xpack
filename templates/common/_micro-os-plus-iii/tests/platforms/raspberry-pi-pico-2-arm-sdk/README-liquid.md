# platforms/raspberry-pi-pico-2-arm-sdk

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

Support files for building the Cortex-M33 tests to run on the Raspberry Pi
Pico 2 board (the Arm cores of the RP2350), with the
[Pico SDK](https://www.raspberrypi.com/documentation/pico-sdk/).

The device is `micro-os-plus::iii-device-raspberrypi-rp2350-arm-sdk`, from the
`@micro-os-plus/micro-os-plus-iii-devices-raspberrypi` package; the startup
code, the linker script, the CMSIS headers, and the drivers are those of
the Pico SDK.

For the same tests without the Pico SDK libraries, see
`raspberry-pi-pico-2-arm`.

The code is compiled for the FPU of the Cortex-M33 (`-mcpu=cortex-m33` and
`-mfloat-abi=hard`).
The processor options are set by the device.

## Prerequisites

- [Raspberry Pi Pico 2 or Pico 2 with headers](https://www.raspberrypi.com/documentation/microcontrollers/pico-series.html#pico2)
- [Raspberry Pi Debug Probe](https://www.raspberrypi.com/products/debug-probe/)

The **Pico 2 with headers** has a small 3 pin connector soldered, which can
be directly connected to the Debug Probe, without any custom wiring.

The **Debug Probe** is a cheap SWD (Serial Wire Debug) probe, implementing
CMSIS-DAP; for best results, this probe requires a recent OpenOCD (>= 0.12),
the current Raspberry OpenOCD fork (0.11.x) is too verbose for the use with
semihosting.

## CMake library

The platform is the CMake interface library
`micro-os-plus::iii-platform-raspberry-pi-pico-2-arm-sdk`, defined in
`CMakeLists.txt`, which is generated from `xcdl-library.jsonc` by the
`xcdl-export` action; the tests link it by its generic name,
`micro-os-plus::platform`, defined in `cmake/libraries-aliases.cmake`.
It is not archived in a static library, since some of its sources override
weak definitions (the startup hooks and the exception handlers), which the
linker does not take from a library.

To shorten the builds, its sources, and those of the architecture and of the
Pico SDK, are also available as an objects library, compiled only once,
`micro-os-plus::iii-platform-raspberry-pi-pico-2-arm-sdk-objects-library`,
with the generic name `micro-os-plus::platform-objects-library`. It is
compiled with the common `<cmsis-plus/os-app-config.h>`, so the tests which
have their own (`mutex-stress` and `cmsis-os-validator`) link
`micro-os-plus::platform`, which compiles the sources again for each of them.

It defines the `MICRO_OS_PLUS_PLATFORM_RASPBERRY_PI_PICO_2_ARM_SDK` macro,
and the `PICO_RUNTIME_SKIP_INIT_*` macros of the SDK hardware initialisers
called explicitly from `src/hooks.cpp`.

It links `micro-os-plus::iii-architecture-cortexm`, the Cortex-M port. The Pico
SDK libraries (`pico_standard_link`, `pico_crt0`, `pico_platform`,
`pico_runtime_init`, `hardware_clocks`, `hardware_gpio`, `hardware_uart`, and
`cmsis_core`) are listed in `cmake/dependencies-libraries.cmake`. They are linked
to the objects library, in `cmake/artefacts.cmake`, and to the tests which do
not use it.

The compiler and linker options of the tests, including the linker scripts,
are set in `cmake/common-options-library.cmake`.

## Include folders

The folders passed to the compiler are:

- `include`, with `<cmsis-plus/os-app-config.h>`,
  `<cmsis-plus/platform.h>`,
  `<micro-os-plus/micro-test-plus-defines.h>`, and
  `<raspberry-pi-pico-2-arm-sdk/led-green.h>`, `<test-tiny-usart.h>`, and
  `<raspberry-pi-pico-2-arm-sdk/tiny-usart.h>`

## Source files

- `src/hooks.cpp` - the `os_startup_initialize_hardware_early()` (empty) and
  `os_startup_initialize_hardware()` (the SDK hardware initialisers, up to
  the clocks, the coprocessors, and `SystemCoreClockUpdate()`) hooks; it
  also defines the `activity_led` (`platform::led_green`) and turns it on.
- `src/led-green.cpp` - the `platform::led_green` driver of the green LED of
  the board (`PICO_DEFAULT_LED_PIN`), implemented with the GPIO driver of
  the SDK (`hardware_gpio`).
- `src/pico-sdk-integration.c` - the link-time tripwires.

`<cmsis_device.h>`, `runtime_init()` (the entry from the SDK reset handler
into the µOS++ IIIe startup), `SysTick_Handler()` (the RTOS system timer),
and `hard_assertion_failure()` (the failed `hard_assert()` in release
builds) are provided by the device.

## Pico SDK integration

The SDK is added to the build as a subdirectory (its top `CMakeLists.txt`
initialises it), in `cmake/dependencies-folders.cmake`; its settings are in
`cmake/definitions.cmake`: `PICO_BOARD` set to `pico2`, `PICO_PLATFORM` set
to `rp2350-arm-s`, `PICO_CXX_ENABLE_EXCEPTIONS`, and `PICO_NO_PICOTOOL`,
since the tests are programmed from the ELF files, without the UF2 files and
the image hashes that `picotool` generates. The same file enables the C
extensions (`CMAKE_C_EXTENSIONS`), which the RP2350 code of the SDK needs.

- **µOS++ IIIe owns everything from the C library down**: the newlib system
  calls (over semihosting), `exit()` and `_exit()`, the startup sequence
  after the reset, the static constructors, and the free store (`_sbrk()`
  and `malloc()`).
- **The Pico SDK provides** the linker script (`pico_standard_link`), the
  vectors, the image definition block, and the reset handler (`pico_crt0`),
  the platform code and the runtime initialisers (`pico_platform`,
  `pico_runtime_init`), the drivers (`hardware_clocks`, `hardware_gpio`,
  `hardware_uart`), and the CMSIS headers and `SystemCoreClock`
  (`cmsis_core`). They are linked by `cmake/dependencies-libraries.cmake`.
- **`pico_stdlib` and `pico_runtime` must not be linked.** They bring
  `pico_clib_interface`, `pico_stdio`, `pico_printf`, and `pico_malloc`,
  which redefine, or `--wrap`, the newlib system calls, `exit()`,
  `printf()`, `vsnprintf()`, and `malloc()`; the test output would go to the
  UART instead of semihosting. `src/pico-sdk-integration.c` defines
  link-time tripwires (`__wrap_printf()`, `__wrap_vsnprintf()`, and
  `__wrap_malloc()`), which fail the link with a `multiple definition` error
  if these libraries are ever linked.
- **The SDK `sem_init()`** (`pico/sem.h`, in `pico_sync`, brought by
  `pico_time`) has the same name as the POSIX function, and would replace the
  weak definition of the POSIX layer, without any linker message; the first
  `sem_wait()` would then block forever. A private definition of the device
  (`privateDefines`) renames it to
  `pico_sdk_sem_init()` wherever the SDK sources are compiled. The programs
  which compile these sources themselves, through `micro-os-plus::platform`,
  get the definition in all their files, so they must not use the POSIX
  `sem_init()`.
- **The exception handlers** of µOS++ IIIe and of its Cortex-M port
  (`NMI_Handler()`, `HardFault_Handler()`, `MemManage_Handler()`,
  `BusFault_Handler()`, `UsageFault_Handler()`, `SVC_Handler()`,
  `PendSV_Handler()`, and `SysTick_Handler()`) and the interrupt handlers
  with CMSIS names (for example `TIMER0_IRQ_0_Handler()`, used by the CMSIS
  RTOS validator) are in the SDK vector table, since the SDK renames its
  `isr_*` entries to the CMSIS names (`cmsis/rename_exceptions.h`, included
  by the configuration header that the SDK generates,
  `pico/config_autogen.h`).
- **The compiler warnings** are relaxed in
  `cmake/common-options-library.cmake`, only for the C and assembly sources
  (`-Wno-undef`, `-Wno-c++-compat`, `-Wno-missing-prototypes`,
  `-Wno-missing-declarations`, `-Wno-nested-externs`,
  `-Wno-bad-function-cast`, `-Wno-padded`, and `-Wno-arith-conversion`),
  since the SDK sources are not written for them; the C++ sources of µOS++
  IIIe and of the tests keep the full set.

The startup sequence is:

1. The SDK reset handler (`_reset_handler()` in `pico_crt0`) copies the
   `.data` sections, clears the `.bss` section, and calls `runtime_init()`.
2. `runtime_init()`, which without `pico_runtime` is only an empty weak
   function, is replaced by the device, and calls the µOS++ IIIe
   `Reset_Handler()`, which never returns; the SDK `main()` and `exit()`
   calls are not reached.
3. `Reset_Handler()` disables the interrupts, sets VTOR, enables the FPU,
   fills the main stack with the pattern used to measure its usage, and
   calls `_start()`, which initialises the `.data` and `.bss` sections again
   (with the symbols of `linker-scripts/micro-os-plus-symbols.ld`), and
   enables the interrupts.
4. `os_startup_initialize_hardware()` calls the first SDK hardware
   initialisers, in the SDK order: the resets of the boot ROM state, the
   early resets, the USB power down, the clocks (150 MHz), and the
   post-clock resets, then enables the coprocessors (the GPIO coprocessor is
   used by the SDK GPIO driver). They are excluded from `__preinit_array`
   (by the `PICO_RUNTIME_SKIP_INIT_*` definitions of `xcdl-library.jsonc`),
   so they run only once. It then updates `SystemCoreClock`, and turns the
   LED on.
5. `_start()` initialises the trace output and the free store, then runs
   `__preinit_array`, where the SDK libraries register their other runtime
   initialisers (the spin locks, the boot locks, the mutexes, the RAM vector
   table, the default alarm pool, and the IRQ priorities), and the static
   constructors, then `main()`.

## Memory range

The memory map and the sections are those of the SDK (`memmap_default.ld`);
`linker-scripts/micro-os-plus-symbols.ld` adds the symbols required by the
µOS++ IIIe startup.

- FLASH: 0x1000_0000-0x103F_FFFF (4 MB); the vectors table starts at
  0x1000_0000, followed by the image definition block of `pico_crt0`
- RAM: 0x2000_0000-0x2007_FFFF (512 KB), for the RAM vector table, the data,
  and the free store (`_Heap_Begin` is the SDK `__end__`)
- SCRATCH_X and SCRATCH_Y: 0x2008_0000-0x2008_1FFF (8 KB), for the main
  (interrupts) stack; the SDK `.scratch_x` and `.scratch_y` sections must
  stay empty (a link-time `ASSERT` checks it)
- stack: 0x2008_2000 (top of `SCRATCH_Y`)

## OpenOCD invocation

The tests are run by CTest, with `add_openocd_test()`
(`cmake/common-functions.cmake`); the arguments are in
`cmake/artefacts.cmake`. To run a test manually, from the `tests` folder,
program it and run it with semihosting:

```sh
openocd \
      -c "gdb port disabled" \
      -c "tcl port disabled" \
      -c "telnet port disabled" \
      -c "set USE_CORE 0" \
      -f interface/cmsis-dap.cfg \
      -c "adapter speed 5000" \
      -f target/rp2350.cfg \
      -c "program build/<configuration>/unit-cpp-api-test.elf verify" \
      -c "arm semihosting enable" \
      -c "arm semihosting_cmdline unit-cpp-api-test" \
      -c "reset halt" \
      -c "resume"
```

The `reset halt` and `resume` pair is used instead of `reset`, since an
early semihosting call may halt the core while OpenOCD is still in the reset
procedure, and remain unserviced. Between consecutive tests, CTest waits for
the USB connection of the probe to settle
(`XPACK_OPENOCD_USB_SETTLE_DELAY_SECONDS`, 2 seconds by default).

## Eclipse OpenOCD launcher

To debug a test in Eclipse, create a GDB OpenOCD Debugging launcher, with:

- the **Main** tab:
  - C/C++ Application: the absolute path to the ELF file
- the **Debugger** tab:
  - OpenOCD Setup, Executable path: the absolute path to `openocd`
  - OpenOCD Setup, Config options: `-f "interface/cmsis-dap.cfg"`,
    `-c "adapter speed 5000"`, and `-f "target/rp2350.cfg"`
  - GDB Client Setup, Executable path: the absolute path to
    `arm-none-eabi-gdb`
  - GDB Client Setup, Commands: `set mem inaccessible-by-default off` and
    `set remotetimeout 4000`
- the **Startup** tab:
  - Initialization commands: `monitor arm semihosting_cmdline unit-cpp-api-test`
  - Set breakpoint at: `_start`

## USART test

The `tiny-usart` test (`tiny-usart-test`) is disabled by default; to enable it,
configure the build with `-D XPACK_ENABLE_TINY_USART_TEST=ON`.

The test sends a few lines of text through `UART0` at 115200 baud (8 data
bits, no parity, one stop bit), with the minimal `platform::tiny_usart` driver
(`open()`, `write()`, and `close()`, by polling, with the UART driver of the Pico SDK (`hardware_uart`)).
The transmitter is GPIO0, the pin that the Raspberry Pi Debug Probe expects on
its UART connector (the receiver of the probe is wired to GPIO0, the
transmitter of the probe to GPIO1, and the grounds are connected; the single
3 pin debug connector of the Pico H carries only SWD).

The test does not check the characters sent; to see them, connect a terminal
program to the serial port of the probe before running the test.

On macOS, the port of the probe is a `/dev/cu.usbmodem*` device (use the
`cu.` form, not the `tty.` one). To find it:

```sh
ls /dev/cu.usbmodem*
```

A graphical terminal program, such as
[CoolTerm](https://freeware.the-meiers.org/), can be used. In its Options
dialogue, select the `cu.usbmodem*` port, 115200 baud, 8 data bits, no
parity, one stop bit, and no flow control, then click Connect before running
the test.

Only one program can use the port at a time; click Disconnect (or quit the
program) when finished, otherwise the next program, or the next run of the
test, may find the port busy.

The driver uses no interrupts, no DMA, and no buffers, and cannot receive.

## Links

- [Pico SDK](https://www.raspberrypi.com/documentation/pico-sdk/)

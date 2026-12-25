# platforms/synthetic-posix

> DO NOT EDIT! Automatically generated from template file:
> {{fromFilePath}}

Support files for building the tests to run as native processes on POSIX
hosts (macOS and GNU/Linux), with the synthetic POSIX port of µOS++ IIIe,
which runs each thread on its own host thread.

The platform has no device; it links the architecture directly.

## Prerequisites

- macOS or GNU/Linux
- the system compiler (GCC or clang), or the xPack GCC and clang toolchains,
  installed by `xpm` in the build folders

## CMake library

The platform is the CMake interface library `micro-os-plus::platform`
(target `micro-os-plus-platform-interface`), defined in `CMakeLists.txt`. It
has no sources of its own; it sets the compiler and linker options of the
tests.

It defines the `MICRO_OS_PLUS_PLATFORM_SYNTHETIC_POSIX` macro, and links:

- `micro-os-plus::iii-architecture-synthetic-posix`, the synthetic POSIX port

To test the previous implementation of the port, which is cooperative and
runs the threads on the user contexts of `libucontext`, configure the build
with `-D XPACK_SYNTHETIC_POSIX_USE_LIBUCONTEXT=ON`; it links
`micro-os-plus::iii-architecture-synthetic-posix-libucontext` instead.

## Include folders

The folders passed to the compiler are:

- `include`, with `<cmsis-plus/platform.h>`

## Source files

None; the platform has no source files of its own.

## Shared libraries

The programs built with toolchains installed in custom locations (such as
the xPack GCC and clang) need the shared libraries of those toolchains, not
the similar system libraries, which might not be compatible.

On macOS and GNU/Linux, `CMakeLists.txt` asks the compiler for the folders
of its libraries (`scripts/get-libraries-paths.mjs`), and passes them to the
linker, with `-Wl,-rpath` and `-L`.

## Running the tests

The tests are run by CTest, as native processes, with the arguments in
`cmake/artefacts.cmake`. To run a test manually, invoke it from the build
folder (`build/<configuration>`):

```sh
./unit-cpp-api-test
```

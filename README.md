# gba-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)

The GBA SDK lets you make Game Boy Advance programs with clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm). The programs
are cartridge ROMs (`.gba`) for the ARM7TDMI. The SDK has start code, a
linker script, headers for the hardware, a small hardware library, a C
library ([picolibc](https://github.com/clang-retro/picolibc)), C++26
with libc++, and a tool that makes the ROM. The tests run in mGBA. We
wrote all of the files, and you can redistribute all of them. The SDK
has no Nintendo files: the ROM tool reads the header logo from a file
that you supply. Programs for devkitPro libgba also compile with the
SDK.

## Quick start

Build the sysroot ([Building the sysroot](docs/building.md)), put
`cfg/gba.cfg` next to clang, then:

```sh
clang --config=gba.cfg -O2 hello.c -o hello.elf
python3 armv4t-gba/share/gba-sdk/gbafix.py hello.elf -o hello.gba -t HELLO
mgba hello.gba
```

To start a CMake project, use the [CMake template](https://github.com/clang-retro/cmake-template):

```sh
cmake -B build -DCLANG_RETRO_TARGET=gba
cmake --build build
```

Refer to [Start a CMake project](docs/cmake.md).

## Documentation

- [Using the SDK](docs/using.md)
- [Memory and sections](docs/memory.md)
- [The hardware library](docs/libgba.md)
- [devkitPro libgba](docs/devkitpro-libgba.md)
- [Making a ROM](docs/rom.md)
- [Tests and mGBA](docs/testing.md)
- [Building the sysroot](docs/building.md)
- [Not there yet](docs/status.md)
- [Contributing](CONTRIBUTING.md)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project. Refer to [LICENSE](LICENSE) and
[docs/license.md](docs/license.md).

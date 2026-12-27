# gba-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)

The GBA SDK lets you make Game Boy Advance programs with clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm). The programs
are cartridge ROMs for the ARM7TDMI. The SDK has start code, hardware
headers, a small hardware library, a C library, the C++ library and a
tool that makes the ROM. Programs for devkitPro libgba also compile.
The tests run in mGBA. We wrote all of the files, so you can
redistribute them. The SDK does not include Nintendo files.

## Get started

- [Quick start](docs/quick-start.md)
- [Start a CMake project](docs/cmake.md).
- [Build the sysroot](docs/building.md)

## Documentation

- [Using the SDK](docs/using.md)
- [Memory and sections](docs/memory.md)
- [The hardware library](docs/libgba.md)
- [devkitPro libgba](docs/devkitpro-libgba.md)
- [Making a ROM](docs/rom.md)
- [Tests and mGBA](docs/testing.md)
- [Not done yet](docs/status.md)
- [Contributing](CONTRIBUTING.md)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project. Refer to [LICENSE](LICENSE) and [docs/license.md](docs/license.md).

# Quick start

1. Build the sysroot. Refer to [Building the sysroot](building.md).
2. Put `cfg/gba.cfg` in the directory of clang.
3. Compile the program, make the ROM and run it in mGBA:

```sh
clang --config=gba.cfg -O2 hello.c -o hello.elf
python3 armv4t-gba/share/gba-sdk/gbafix.py hello.elf -o hello.gba -t HELLO
mgba hello.gba
```

The ROM tool reads the header logo from a file that you supply. The SDK
does not include Nintendo files. Refer to [Making a ROM](rom.md).

To start a CMake project, use the
[CMake template](https://github.com/clang-retro/cmake-template):

```sh
cmake -B build -DCLANG_RETRO_TARGET=gba
cmake --build build
```

Refer to [Start a CMake project](cmake.md).

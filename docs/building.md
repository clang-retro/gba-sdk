# Building the sysroot

`build-sysroot.sh` makes the `armv4t-gba` sysroot. `build-libcxx.sh`
adds the C++ libraries.

## What you need

- The clang-retro toolchain (clang, lld, `llvm-ar`).
- A checkout of [clang-retro/picolibc](https://github.com/clang-retro/picolibc).
- A checkout of [clang-retro/llvm](https://github.com/clang-retro/llvm).
  The scripts use its `compiler-rt`, `runtimes`, `libcxx`, `libcxxabi`,
  `libunwind` and `cmake` directories.
- meson, ninja and CMake 3.31 or later.

## Build

```sh
BIN=/path/to/toolchain/bin LLVM_SRC=/path/to/llvm \
PICOLIBC_SRC=/path/to/picolibc ./build-sysroot.sh /path/to/toolchain/armv4t-gba
BIN=/path/to/toolchain/bin LLVM_SRC=/path/to/llvm \
./build-libcxx.sh /path/to/toolchain/armv4t-gba
cp cfg/gba.cfg /path/to/toolchain/bin/
```

`WORK` sets the build directory (default: `./build-gba` and
`./build-gba-cxx`).

## What the sysroot has

| Path | What it is |
| --- | --- |
| `include/` | The picolibc headers, `gba.h`, `gba/` and (after `build-libcxx.sh`) `c++/v1/`. |
| `lib/libc.a`, `lib/libm.a` | picolibc, Thumb code. |
| `lib/libclang_rt.builtins.a` | The compiler-rt builtins, ARM code. |
| `lib/libgba.a` | The start code and the hardware library. |
| `lib/gba.ld` | The linker script. |
| `lib/libc++.a`, `lib/libc++abi.a`, `lib/libunwind.a` | The C++ libraries, with exceptions. |
| `share/gba-sdk/gbafix.py` | The ROM tool. |
| `share/licenses/` | The licenses of the SDK, picolibc, compiler-rt and libc++. |

All of the files can be redistributed.

## The picolibc build

The script builds picolibc with `cross/thumbv4t-gba.txt`,
`--buildtype=minsize`, `-Dposix-console=true` (standard I/O on `read()`
and `write()`, which `libgba.a` has), `-Dsingle-thread=true` and
`-Dthread-local-storage=false`. The compiler-rt builtins are ARM code,
because their assembly files need conditional instructions that
Thumb-1 does not have.

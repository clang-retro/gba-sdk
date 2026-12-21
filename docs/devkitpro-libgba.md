# devkitPro libgba

Many GBA programs and tutorials use libgba of devkitPro. The SDK can
build them: `build-libgba.sh` builds libgba with clang, and
`cfg/gba-libgba.cfg` compiles and links programs against it.

## Build libgba

```sh
tools/get-libgba.sh ~/libgba
BIN=/opt/clang-retro/bin LIBGBA_SRC=~/libgba \
  ./build-libgba.sh /opt/clang-retro/armv4t-gba
cp cfg/gba-libgba.cfg /opt/clang-retro/bin/
```

`get-libgba.sh` gets the tested version of the sources from GitHub.
`build-libgba.sh` applies `patches/libgba.patch` and puts the library
in `armv4t-gba/libgba/`. Do `build-sysroot.sh` first.

## Compile a libgba program

```sh
clang --config=gba-libgba.cfg -O2 game.c -o game.elf
python3 armv4t-gba/share/gba-sdk/gbafix.py game.elf -o game.gba -t GAME
```

`gba-libgba.cfg` is `gba.cfg` with these changes:

| Change | Why |
| --- | --- |
| `-isystem .../libgba/include` | `<gba.h>` and the other headers are the libgba headers. |
| `.../libgba/lib/libgba.a` before the SDK library | The libgba functions come first. The SDK library gives the start code, `write()` and the other system calls. |
| `-Diprintf=printf` and the other `i` names | newlib has `iprintf()`, `siprintf()` and others. picolibc does not have them. |

`examples/libgba-demo.c` shows a libgba program: `irqInit()`,
`consoleDemoInit()`, `scanKeys()` and the BIOS calls.

## What is different from devkitARM

- The start code, the linker script and the C library come from the
  SDK. The sections of `gba_base.h` (`IWRAM_CODE`, `EWRAM_DATA`,
  `EWRAM_BSS`, ...) go to the same memory as in devkitARM.
- The libgba console gets `stdout` and `stderr` through a hook in the
  SDK `write()`, not through the newlib `devoptab`. `stdout` has a
  buffer: call `fflush(stdout)` to show text that has no newline.
- The SDK BIOS functions are weak symbols. The libgba BIOS functions
  replace them.
- The debug log of mGBA (`[gba-exit N]` and the text of `printf`) also
  works in libgba programs.

## The patch

`patches/libgba.patch` changes these files:

| File | Change |
| --- | --- |
| `src/Div.s`, `src/DivArm.s`, `src/Reset.s`, `src/mappy_print.c` | `movs` and `ands` for the clang assembler. The machine code does not change. |
| `src/console.c` | The SDK hook in place of `devoptab`; `sscanf` in place of `siscanf`. |
| `include/disc_io.h` | Includes `stddef.h` for `NULL`. |

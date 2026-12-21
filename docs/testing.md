# Tests and mGBA

`tests/run-tests.sh` builds the examples and the tests at `-O0`, `-O2`
and `-Os`, and runs them in mGBA. The tests use the replacement BIOS of
mGBA, so they need no Nintendo file.

## mgba-run

`tools/mgba-run.c` runs a ROM in mGBA without a window. Build it
against libmgba (Ubuntu: `libmgba-dev`):

```sh
cc -O2 tools/mgba-run.c -o mgba-run -lmgba -lz
./mgba-run -f 600 -s shot.png game.gba
```

| Option | What it does |
| --- | --- |
| `-f FRAMES` | Stop after this many frames (default 600, 10 seconds). |
| `-s SHOT.png` | Write a screenshot when the program stops. |
| `-S FRAME` | Take the screenshot at this frame. |
| `-k FRAME:KEYS` | From FRAME on, hold the keys of the bit mask KEYS (bit 0 is A). |
| `-v` | Also show the warnings of mGBA. |

The tool prints the debug log of the program on standard output. When
the program exits, the tool stops with the exit status of the program.
When the frames run out, the status is 124.

## What the tests check

| Test | What it checks |
| --- | --- |
| `tests/abitest.c` | The start code, the RAM sections, ARM and Thumb interworking, 64-bit and soft-float helpers, `malloc` in EWRAM, `setjmp`, the BIOS, timer interrupts, DMA, `memcpy` and `memset` on all alignments, SRAM. |
| `examples/hello.c` | The text console and `printf`; the test checks pixels of the screenshot. |
| `examples/mode3.c` | Mode 3 graphics and the keypad (the runner presses A); the test checks pixels. |
| `examples/cxx26.cpp` | C++26 with libc++: ranges, `std::format`, coroutines, exceptions, RTTI. |
| `examples/libgba-demo.c` | devkitPro libgba: interrupts, console, keys, BIOS calls (with `CFG_LIBGBA`); the test checks pixels. |
| `tests/bench.c` | The speed of `memcpy` and `memset` (no pass or fail). |
| `gbafix.py` | The header fields, the logo from a file, the checksum, the padding. |

The `check` workflow runs the tests for each pull request and each push
to `main`.

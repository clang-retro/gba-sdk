# The hardware library

`#include <gba.h>` gives all of the headers. `libgba.a` has the code.
The API reference has each function.

| Header | What it has |
| --- | --- |
| `gba/base.h` | The types (`u8` to `s32`, `vu16`), the memory map, the section macros. |
| `gba/video.h` | The display registers, backgrounds, objects, palettes, colors, `vid_vsync()`, mode 3 helpers. |
| `gba/input.h` | The keypad: `key_poll()`, `key_hit()`, `key_is_down()`. |
| `gba/irq.h` | Interrupts: `irq_init()`, `irq_set()`, `irq_enable()`. |
| `gba/dma.h` | The four DMA channels: `dma_transfer()`, `dma3_cpy32()`. |
| `gba/timer.h` | The four timers and a cycle counter (`profile_start()`). |
| `gba/sound.h` | The sound registers. |
| `gba/bios.h` | The BIOS functions: `VBlankIntrWait()`, `Div()`, `Sqrt()`, `CpuFastSet()`, `LZ77UnCompVram()`, and the others. |
| `gba/save.h` | Battery-backed SRAM: `sram_read()`, `sram_write()`. |
| `gba/debug.h` | The debug log of mGBA. |
| `gba/console.h` | A text console on a background, with an 8x8 font. |

## The interrupt handler

The handler is ARM code in IWRAM. It takes the lowest interrupt that is
on and requested, acknowledges it in `REG_IF` and in the BIOS copy (for
`IntrWait`), and calls the C function from `irq_set()`. The C function
runs in system mode on the program stack with interrupts off.

## memcpy and memset

`libgba.a` replaces `memcpy` and `memset` of picolibc (and the
`__aeabi_memcpy` and `__aeabi_memset` functions that the compiler calls)
with ARM code in IWRAM. `tests/bench.c` measures them. In mGBA, a copy
of 4 KiB in IWRAM takes these cycles:

| Method | Cycles |
| --- | --- |
| SDK `memcpy`, same word alignment | 3,103 |
| SDK `memcpy`, same halfword alignment | 18,548 |
| SDK `memcpy`, other alignment | 36,969 |
| picolibc byte loop | 73,800 |
| Thumb word loop | 14,400 |
| BIOS `CpuFastSet` | 3,116 |
| DMA 3 | 2,154 |

A `memset` of 4 KiB takes 1,800 cycles; a byte loop takes 57,371.

## The console font

The console uses the X11 `5x8` font (ISO 8859-1), which is in the public
domain. `tools/gen-font.py` makes `lib/font.c` from the font file of the
`xfonts-base` package.

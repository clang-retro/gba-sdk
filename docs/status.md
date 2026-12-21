# Not there yet

These parts are not in the SDK at this time:

- **Multiboot programs.** The SDK makes cartridge programs only. A
  program that loads into EWRAM over the link cable needs another start
  code and linker script.
- **Flash and EEPROM saves.** `gba/save.h` has SRAM only.
- **A sound mixer and a sprite library.** The headers have the
  registers. Libraries such as libtonc and Butano (zlib license) are
  candidates to import.
- **Clocks.** `clock()`, `time()` and the C++ clocks have no time
  source. `profile_start()` counts cycles.
- **One step to a ROM.** clang makes an ELF file, and `gbafix.py` makes
  the ROM. A clang driver for the GBA will do both steps.
- **Tests on hardware.** The tests run in mGBA only.
- **The toolchain release.** The sysroot is not yet in the clang-retro
  release packages and `install.sh`. Build it with `build-sysroot.sh`.

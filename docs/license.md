# License

Copyright (C) clang-retro contributors.

The clang-retro GBA SDK is free software under the Apache License v2.0
with LLVM Exceptions (`Apache-2.0 WITH LLVM-exception`), the license of
the LLVM Project. The full text is in [LICENSE](../LICENSE). If you
compile a program with the SDK and parts of the SDK go into the program,
the LLVM exception lets you distribute the program without the notices
that sections 4(a), 4(b) and 4(d) of the license ask for.

The sysroot also has picolibc (BSD licenses, in
`share/licenses/picolibc-COPYING`), the compiler-rt builtins and libc++
(the license of LLVM, in `share/licenses/compiler-rt-LICENSE` and
`share/licenses/libcxx-LICENSE`).

`build-libgba.sh` adds devkitPro libgba. It is under the GNU Library
General Public License version 2 with exceptions (in
`share/licenses/libgba-license.txt`): you can link it statically into a
program without the source code of the program, but the program must
say that it uses libgba. The repository has only our patch to it
(`patches/libgba.patch`), under the same license as libgba.

The console font comes from the X11 `5x8` font, which is in the public
domain.

The SDK has no files from the Nintendo SDK, from the GBA BIOS or from
cartridges. It does not have the Nintendo logo of the cartridge header:
`gbafix.py` reads it from a file that the user supplies.

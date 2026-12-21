#!/bin/sh
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
#
# Build devkitPro libgba for the armv4t-gba sysroot, so that programs
# written for libgba compile with cfg/gba-libgba.cfg. The script applies
# patches/libgba.patch to a copy of the sources and builds all of the
# library as Thumb code.
#
#   BIN=... LIBGBA_SRC=... ./build-libgba.sh OUT
#
#   BIN         directory with clang and llvm-ar
#   LIBGBA_SRC  devkitPro libgba sources (tools/get-libgba.sh)
#   WORK        build directory (default: ./build-libgba)
#
# OUT must already have the sysroot of build-sysroot.sh. The script adds
# OUT/libgba/include, OUT/libgba/lib/libgba.a and
# OUT/share/licenses/libgba-license.txt.
set -e
out=${1:?usage: build-libgba.sh OUT}
: "${BIN:?set BIN}" "${LIBGBA_SRC:?set LIBGBA_SRC}"
here=$(cd "$(dirname "$0")" && pwd)
WORK=${WORK:-$PWD/build-libgba}
rm -rf "$WORK"
mkdir -p "$WORK"
out=$(cd "$out" && pwd) WORK=$(cd "$WORK" && pwd)
src=$WORK/src

# A patched copy of the sources.
mkdir -p "$src"
cp -R "$LIBGBA_SRC/include" "$LIBGBA_SRC/src" "$LIBGBA_SRC/data" \
  "$LIBGBA_SRC/libgba_license.txt" "$src/"
(cd "$src" && patch -s -p1 <"$here/patches/libgba.patch")

# The console font (data/amiga.fnt) as C, in place of the bin2o step of
# the devkitPro makefile.
python3 - "$src/data/amiga.fnt" "$WORK" <<'PY'
import sys
data = open(sys.argv[1], "rb").read()
with open(sys.argv[2] + "/amiga_fnt.h", "w") as h:
    h.write("extern const unsigned char amiga_fnt[];\n"
            "extern const unsigned int amiga_fnt_size;\n")
with open(sys.argv[2] + "/amiga_fnt.c", "w") as c:
    c.write("const unsigned char amiga_fnt[%d] __attribute__((aligned(4))) = {\n" % len(data))
    for i in range(0, len(data), 16):
        c.write("  " + ", ".join(str(b) for b in data[i:i + 16]) + ",\n")
    c.write("};\nconst unsigned int amiga_fnt_size = %d;\n" % len(data))
PY

# Compile everything, as the devkitPro makefile does (-O3 there; -O2
# here, the default of the SDK).
cflags="--target=armv4t-none-eabi -mcpu=arm7tdmi -mthumb -mfloat-abi=soft --sysroot=$out"
mkdir -p "$WORK/obj"
for f in "$src"/src/*.c "$src"/src/*.s "$src"/src/BoyScout/*.c \
    "$src"/src/disc_io/*.c "$src"/src/disc_io/*.s "$WORK/amiga_fnt.c"; do
  [ -f "$f" ] || continue
  case $f in
    *.s) "$BIN/clang" $cflags -c "$f" -o "$WORK/obj/$(basename "$f").o" ;;
    *) "$BIN/clang" $cflags -O2 -ffunction-sections -fdata-sections \
         -Wno-switch -Wno-multichar -Wno-header-guard -Wno-unused-function \
         -I"$src/include" -I"$WORK" -c "$f" -o "$WORK/obj/$(basename "$f").o" ;;
  esac
done

rm -rf "$out/libgba"
mkdir -p "$out/libgba/lib" "$out/share/licenses"
cp -R "$src/include" "$out/libgba/"
"$BIN/llvm-ar" rcs "$out/libgba/lib/libgba.a" "$WORK"/obj/*.o
cp "$src/libgba_license.txt" "$out/share/licenses/libgba-license.txt"
echo "libgba written to $out/libgba"

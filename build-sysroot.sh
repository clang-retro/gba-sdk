#!/bin/sh
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
#
# Build the armv4t-gba sysroot of the Game Boy Advance SDK: picolibc and
# the compiler-rt builtins for the ARM7TDMI (Thumb), the SDK library
# (libgba.a: start code, interrupts, BIOS calls, debug output, console,
# fast memcpy), the linker script, the hardware headers and the ROM tool.
#
#   BIN=... LLVM_SRC=... PICOLIBC_SRC=... ./build-sysroot.sh OUT
#
#   BIN           directory with clang, llvm-ar and the other LLVM tools
#   LLVM_SRC      clang-retro/llvm checkout (compiler-rt)
#   PICOLIBC_SRC  clang-retro/picolibc checkout
#   WORK          build directory (default: ./build-gba)
#
# OUT gets include/, lib/ (libc.a, libm.a, libclang_rt.builtins.a,
# libgba.a, gba.ld), share/gba-sdk/ (gbafix.py) and share/licenses/.
# Everything in it can be redistributed. build-libcxx.sh adds C++.
set -e
out=${1:?usage: build-sysroot.sh OUT}
: "${BIN:?set BIN}" "${LLVM_SRC:?set LLVM_SRC}" "${PICOLIBC_SRC:?set PICOLIBC_SRC}"
here=$(cd "$(dirname "$0")" && pwd)
WORK=${WORK:-$PWD/build-gba}
mkdir -p "$out/include" "$out/lib" "$WORK"
out=$(cd "$out" && pwd) WORK=$(cd "$WORK" && pwd)
PATH=$BIN:$PATH
export PATH
target=armv4t-none-eabi
cflags="--target=$target -mcpu=arm7tdmi -mthumb -mfloat-abi=soft"

# picolibc: Thumb code, stdio on read() and write() (lib/syscalls.c).
rm -rf "$WORK/picolibc" "$WORK/picolibc-install"
meson setup "$WORK/picolibc" "$PICOLIBC_SRC" \
  --cross-file "$here/cross/thumbv4t-gba.txt" --buildtype=minsize \
  -Dc_std=c11 -Dmultilib=false -Dpicocrt=false -Dsemihost=false \
  -Dtests=false -Dposix-console=true -Dsingle-thread=true \
  -Dthread-local-storage=false -Dspecsdir=none -Dmb-capable=true \
  -Dio-long-long=true -Dio-pos-args=true \
  --prefix="$WORK/picolibc-install" >"$WORK/picolibc.log" 2>&1 ||
  { tail -20 "$WORK/picolibc.log"; exit 1; }
ninja -C "$WORK/picolibc" install >>"$WORK/picolibc.log" 2>&1 ||
  { grep -E 'error|FAILED' "$WORK/picolibc.log" | head -20; exit 1; }
cp -R "$WORK/picolibc-install/include/." "$out/include/"
cp "$WORK/picolibc-install/lib/libc.a" "$WORK/picolibc-install/lib/libm.a" \
  "$out/lib/"

# compiler-rt builtins: division, 64-bit arithmetic, soft float and the
# __aeabi helpers. They are ARM code: their assembly files need the
# conditional instructions that Thumb-1 does not have.
armflags="--target=$target -mcpu=arm7tdmi -marm -mfloat-abi=soft"
cmake -G Ninja -S "$LLVM_SRC/compiler-rt/lib/builtins" -B "$WORK/builtins" \
  -DCMAKE_SYSTEM_NAME=Generic -DCMAKE_BUILD_TYPE=MinSizeRel \
  -DCMAKE_C_COMPILER="$BIN/clang" -DCMAKE_ASM_COMPILER="$BIN/clang" \
  -DCMAKE_C_COMPILER_TARGET=$target -DCMAKE_ASM_COMPILER_TARGET=$target \
  -DCMAKE_C_FLAGS="$armflags --sysroot=$out -ffunction-sections" \
  -DCMAKE_ASM_FLAGS="$armflags" \
  -DCMAKE_AR="$BIN/llvm-ar" -DCMAKE_RANLIB="$BIN/llvm-ranlib" \
  -DCMAKE_NM="$BIN/llvm-nm" \
  -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
  -DCOMPILER_RT_DEFAULT_TARGET_ONLY=ON -DCOMPILER_RT_OS_DIR=gba \
  -DCOMPILER_RT_BAREMETAL_BUILD=ON \
  -DLLVM_CMAKE_DIR="$BIN/../lib/cmake/llvm" >"$WORK/builtins.log" 2>&1 ||
  { tail -20 "$WORK/builtins.log"; exit 1; }
ninja -C "$WORK/builtins" >>"$WORK/builtins.log" 2>&1 ||
  { grep -E 'error|FAILED' "$WORK/builtins.log" | head -20; exit 1; }
cp "$(find "$WORK/builtins/lib" -name 'libclang_rt.builtins*.a' | head -n 1)" \
  "$out/lib/libclang_rt.builtins.a"

# The SDK headers and libgba.a.
cp -R "$here/include/." "$out/include/"
rm -rf "$WORK/libgba"
mkdir -p "$WORK/libgba"
for src in "$here"/lib/*.c "$here"/lib/*.S; do
  obj="$WORK/libgba/$(basename "$src").o"
  clang $cflags --sysroot="$out" -Os -ffunction-sections -fdata-sections \
    -Wall -Wextra -Werror -c "$src" -o "$obj"
done
rm -f "$out/lib/libgba.a"
llvm-ar rcs "$out/lib/libgba.a" "$WORK"/libgba/*.o
cp "$here/lib/gba.ld" "$out/lib/"

# The ROM tool.
mkdir -p "$out/share/gba-sdk"
cp "$here/tools/gbafix.py" "$out/share/gba-sdk/"

# The licences.
mkdir -p "$out/share/licenses"
cp "$here/LICENSE" "$out/share/licenses/gba-sdk-LICENSE"
cp "$PICOLIBC_SRC/COPYING.picolibc" "$out/share/licenses/picolibc-COPYING"
cp "$LLVM_SRC/compiler-rt/LICENSE.TXT" "$out/share/licenses/compiler-rt-LICENSE"
echo "Sysroot written to $out"

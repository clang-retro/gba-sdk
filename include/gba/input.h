/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * gba/input.h: the keypad.
 */
#ifndef GBA_INPUT_H
#define GBA_INPUT_H

#include <gba/base.h>

#define REG_KEYINPUT REG16(0x130) /**< key state: a bit is 0 when the key is down */
#define REG_KEYCNT   REG16(0x132) /**< key interrupt control */

/** @name Key bits. */
/**@{*/
#define KEY_A      BIT(0)
#define KEY_B      BIT(1)
#define KEY_SELECT BIT(2)
#define KEY_START  BIT(3)
#define KEY_RIGHT  BIT(4)
#define KEY_LEFT   BIT(5)
#define KEY_UP     BIT(6)
#define KEY_DOWN   BIT(7)
#define KEY_R      BIT(8)
#define KEY_L      BIT(9)
#define KEY_MASK   0x03FFu
/**@}*/

/** @name REG_KEYCNT bits. */
/**@{*/
#define KCNT_IRQ   BIT(14) /**< request an interrupt */
#define KCNT_AND   BIT(15) /**< all keys must be down (else one key) */
/**@}*/

GBA_EXTERN_C_BEGIN

/** The key state of the last two key_poll() calls. */
extern u16 __key_curr, __key_prev;

/** Read the keypad. Call it one time each frame before the other key
 * functions. */
GBA_INLINE void key_poll(void)
{
  __key_prev = __key_curr;
  __key_curr = ~REG_KEYINPUT & KEY_MASK;
}

/** Give the keys of @p key that are down now. */
GBA_INLINE u32 key_is_down(u32 key) { return __key_curr & key; }
/** Give the keys of @p key that went down at the last key_poll(). */
GBA_INLINE u32 key_hit(u32 key) { return (__key_curr & ~__key_prev) & key; }
/** Give the keys of @p key that went up at the last key_poll(). */
GBA_INLINE u32 key_released(u32 key) { return (~__key_curr & __key_prev) & key; }
/** Give -1, 0 or +1 for the horizontal direction of the D-pad. */
GBA_INLINE int key_tri_horz(void)
{
  return ((__key_curr >> 4) & 1) - ((__key_curr >> 5) & 1);
}
/** Give -1, 0 or +1 for the vertical direction of the D-pad (down is +1). */
GBA_INLINE int key_tri_vert(void)
{
  return ((__key_curr >> 7) & 1) - ((__key_curr >> 6) & 1);
}

GBA_EXTERN_C_END

#endif

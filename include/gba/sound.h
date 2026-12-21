/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * gba/sound.h: the sound registers. The GBA has the four Game Boy sound
 * channels (two square waves, a wave table and noise) and two 8-bit
 * direct sound channels (A and B) that DMA feeds.
 */
#ifndef GBA_SOUND_H
#define GBA_SOUND_H

#include <gba/base.h>

#define REG_SOUND1CNT_L REG16(0x060) /**< channel 1 sweep */
#define REG_SOUND1CNT_H REG16(0x062) /**< channel 1 duty, length, envelope */
#define REG_SOUND1CNT_X REG16(0x064) /**< channel 1 frequency, control */
#define REG_SOUND2CNT_L REG16(0x068) /**< channel 2 duty, length, envelope */
#define REG_SOUND2CNT_H REG16(0x06C) /**< channel 2 frequency, control */
#define REG_SOUND3CNT_L REG16(0x070) /**< channel 3 stop, wave RAM select */
#define REG_SOUND3CNT_H REG16(0x072) /**< channel 3 length, volume */
#define REG_SOUND3CNT_X REG16(0x074) /**< channel 3 frequency, control */
#define REG_SOUND4CNT_L REG16(0x078) /**< channel 4 length, envelope */
#define REG_SOUND4CNT_H REG16(0x07C) /**< channel 4 frequency, control */
#define REG_SOUNDCNT_L  REG16(0x080) /**< channels 1 to 4: volume and left/right */
#define REG_SOUNDCNT_H  REG16(0x082) /**< direct sound control and mix */
#define REG_SOUNDCNT_X  REG16(0x084) /**< master enable and channel status */
#define REG_SOUNDBIAS   REG16(0x088)
#define REG_WAVE_RAM    ((vu32 *)(MEM_IO + 0x090)) /**< four words of wave samples */
#define REG_FIFO_A      REG32(0x0A0)
#define REG_FIFO_B      REG32(0x0A4)

/** @name REG_SOUNDCNT_X bits. */
/**@{*/
#define SNDSTAT_ENABLE BIT(7)
/**@}*/

/** @name REG_SOUNDCNT_L bits. */
/**@{*/
#define SDMG_LVOL(n)   (n)          /**< left volume, 0 to 7 */
#define SDMG_RVOL(n)   ((n) << 4)   /**< right volume, 0 to 7 */
#define SDMG_LSQR1     BIT(8)
#define SDMG_LSQR2     BIT(9)
#define SDMG_LWAVE     BIT(10)
#define SDMG_LNOISE    BIT(11)
#define SDMG_RSQR1     BIT(12)
#define SDMG_RSQR2     BIT(13)
#define SDMG_RWAVE     BIT(14)
#define SDMG_RNOISE    BIT(15)
/**@}*/

/** @name REG_SOUNDCNT_H bits. */
/**@{*/
#define SDS_DMG25      0
#define SDS_DMG50      1
#define SDS_DMG100     2
#define SDS_A100       BIT(2)
#define SDS_B100       BIT(3)
#define SDS_AR         BIT(8)
#define SDS_AL         BIT(9)
#define SDS_ATMR1      BIT(10)
#define SDS_ARESET     BIT(11)
#define SDS_BR         BIT(12)
#define SDS_BL         BIT(13)
#define SDS_BTMR1      BIT(14)
#define SDS_BRESET     BIT(15)
/**@}*/

/** @name Square channel bits (REG_SOUND1CNT_H, REG_SOUND2CNT_L). */
/**@{*/
#define SSQR_LEN(n)    (n)
#define SSQR_DUTY1_8   (0 << 6)
#define SSQR_DUTY1_4   (1 << 6)
#define SSQR_DUTY1_2   (2 << 6)
#define SSQR_DUTY3_4   (3 << 6)
#define SSQR_TIME(n)   ((n) << 8)
#define SSQR_INC       BIT(11)
#define SSQR_DEC       0
#define SSQR_IVOL(n)   ((n) << 12)
/**@}*/

/** @name Frequency register bits (REG_SOUND1CNT_X and the others). */
/**@{*/
#define SFREQ_RATE(n)  ((n) & 0x7FF)
#define SFREQ_TIMED    BIT(14)
#define SFREQ_RESET    BIT(15)
/**@}*/

#endif

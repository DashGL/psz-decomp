// FUN_0205e1dc - readable. matched: src/arm9/FUN_0205e1dc.c
/* Resolve the Main 2D engine BG3 screen/bitmap base address from DISPCNT and BG3CNT registers. */
#include "psz_arm_tail_v1.h"

u32 G2_GetBG3ScrPtr(void)
{
    u32 bg_mode = AT1_REG_DISPCNT & 7;
    u16 bg3cnt = AT1_REG_BG3CNT;
    u32 scr_block = (AT1_REG_DISPCNT & 0x38000000u) >> 27 << 16;
    u32 scr_base = (AT1_U32(bg3cnt) & 0x1f00u) >> 8;

    switch (bg_mode) {
    case 0:
    case 1:
    case 2:
        return scr_block + AT1_VRAM_MAIN_BG_BASE + (scr_base << 11);
    case 3:
    case 4:
    case 5:
        if (bg3cnt & 0x80)
            return (scr_base << 14) + AT1_VRAM_MAIN_BG_BASE;
        return scr_block + AT1_VRAM_MAIN_BG_BASE + (scr_base << 11);
    case 6:
        return 0;
    default:
        return 0;
    }
}

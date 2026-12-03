// FUN_0205e0e4 - readable. matched: src/arm9/FUN_0205e0e4.c
/* Return the Main Engine BG2 screen base address in VRAM for the active DISPCNT BG mode. */
#include "psz_nitro_arm_v5.h"

static inline u32 G2i_GetBgMode(void)
{
    return N5_REG_DISPCNT & GX_DISPCNT_BG_MODE_MASK;
}

static inline u32 G2i_GetScreenBaseSlot(void)
{
    return (N5_REG_DISPCNT & GX_DISPCNT_SCREEN_BASE_MASK) >> GX_DISPCNT_SCREEN_BASE_SHIFT;
}

u32 G2_GetBG2ScrPtr(void)
{
    u32 bg_mode = G2i_GetBgMode();
    u16 bg2_cnt = N5_REG_BG2CNT;
    u32 screen_base = G2i_GetScreenBaseSlot() << 16;
    u32 screen_block = (bg2_cnt & GX_BGCNT_SCREEN_BASE_MASK) >> GX_BGCNT_SCREEN_BASE_SHIFT;
    switch (bg_mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return GX_MAIN_BG_VRAM_BASE + screen_base + (screen_block << 11);
    case 5:
        return (bg2_cnt & GX_BGCNT_COLORMODE_256_BIT)
            ? (GX_MAIN_BG_VRAM_BASE + (screen_block << 14))
            : (GX_MAIN_BG_VRAM_BASE + screen_base + (screen_block << 11));
    case 6:
        return GX_MAIN_BG_VRAM_BASE;
    default:
        return 0;
    }
}

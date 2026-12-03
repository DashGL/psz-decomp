// FUN_0205cfdc - readable. matched: src/arm9/FUN_0205cfdc.c
/* Map each VRAM bank selected in the bitmask A..I to CPU-accessible LCDC mode (0x80). */
#include "psz_nitro_arm_v5.h"

void GXi_EnableBanksForLCDC(u32 banks)
{
    if (banks & GX_VRAM_BIT_A)
        N5_REG_VRAMCNT_A = GX_VRAM_LCDC_ENABLE;
    if (banks & GX_VRAM_BIT_B)
        N5_REG_VRAMCNT_B = GX_VRAM_LCDC_ENABLE;
    if (banks & GX_VRAM_BIT_C)
        N5_REG_VRAMCNT_C = GX_VRAM_LCDC_ENABLE;
    if (banks & GX_VRAM_BIT_D)
        N5_REG_VRAMCNT_D = GX_VRAM_LCDC_ENABLE;
    if (banks & GX_VRAM_BIT_E)
        N5_REG_VRAMCNT_E = GX_VRAM_LCDC_ENABLE;
    if (banks & GX_VRAM_BIT_F)
        N5_REG_VRAMCNT_F = GX_VRAM_LCDC_ENABLE;
    if (banks & GX_VRAM_BIT_G)
        N5_REG_VRAMCNT_G = GX_VRAM_LCDC_ENABLE;
    if (banks & GX_VRAM_BIT_H)
        N5_REG_VRAMCNT_H = GX_VRAM_LCDC_ENABLE;
    if (banks & GX_VRAM_BIT_I)
        N5_REG_VRAMCNT_I = GX_VRAM_LCDC_ENABLE;
}

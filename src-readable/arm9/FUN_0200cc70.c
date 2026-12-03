// FUN_0200cc70 - readable. matched: src/arm9/FUN_0200cc70.c
/* Clear LCDC VRAM, reset sub-BG bank, hide main/sub OAM entries, and zero main/sub palettes. */
#include "psz_arm9_final_a.h"

void FaDisplay_ClearVramOamPal(void)
{
    FaMi_CpuFillFast(0, FA_PTR(FA_VRAM_LCDC_BASE), FA_VRAM_LCDC_SIZE);
    FaGx_ResetBankForSubBG();
    FaMi_CpuFillFast(FA_OAM_HIDE_FILL, FA_PTR(FA_OAM_MAIN_BASE), FA_OAM_SIZE);
    FaMi_CpuFillFast(FA_OAM_HIDE_FILL, FA_PTR(FA_OAM_SUB_BASE), FA_OAM_SIZE);
    FaMi_CpuFillFast(0, FA_PTR(FA_PAL_MAIN_BASE), FA_PAL_SIZE);
    FaMi_CpuFillFast(0, FA_PTR(FA_PAL_SUB_BASE), FA_PAL_SIZE);
}

// FUN_0205f6e8 - readable. matched: src/arm9/FUN_0205f6e8.c
/* Finish sub-engine BG extended palette loading by waiting on DMA and restoring its VRAM bank. */
#include "psz_nitro_arm_v4.h"

void GXS_EndLoadBGExtPltt(void)
{
    u32 dma_ch = g_GxDefaultDmaNo;
    if (dma_ch != GX_DMA_NOT_USE)
        MI_WaitDma(dma_ch);
    GX_SetBankForSubBGExtPltt(g_GxExtPlttLoad.sub_bg_bank);
    g_GxExtPlttLoad.sub_bg_bank = 0;
}

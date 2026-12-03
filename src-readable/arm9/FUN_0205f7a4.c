// FUN_0205f7a4 - readable. matched: src/arm9/FUN_0205f7a4.c
/* Finish sub-engine OBJ extended palette loading by waiting on DMA and restoring its VRAM bank. */
#include "psz_nitro_arm_v4.h"

void GXS_EndLoadOBJExtPltt(void)
{
    u32 dma_ch = g_GxDefaultDmaNo;
    if (dma_ch != GX_DMA_NOT_USE)
        MI_WaitDma(dma_ch);
    GX_SetBankForSubOBJExtPltt(g_GxExtPlttLoad.sub_obj_bank);
    g_GxExtPlttLoad.sub_obj_bank = 0;
}

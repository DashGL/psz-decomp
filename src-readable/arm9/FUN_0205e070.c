// FUN_0205e070 - readable. matched: src/arm9/FUN_0205e070.c
/* Compute the sub-engine BG0 screen data VRAM pointer from DB_BG0CNT. */
#include <psz_nns_g3d.h>

void *G2S_GetBG0ScrPtr(void)
{
    return NNS3D_TO_PTR(NNS3D_SUB_BG_VRAM_BASE
                        + (((NNS3D_REG_BG0CNT_SUB & G2_BGCNT_SCR_BASE_MASK) >> G2_BGCNT_SCR_BASE_SHIFT) << 11));
}

// FUN_0205e090 - readable. matched: src/arm9/FUN_0205e090.c
/* Compute the main-engine BG1 screen data VRAM pointer from BG1CNT and DISPCNT. */
#include <psz_nns_g3d.h>

void *G2_GetBG1ScrPtr(void)
{
    return NNS3D_TO_PTR((((NNS3D_REG_BG1CNT_MAIN & G2_BGCNT_SCR_BASE_MASK) >> G2_BGCNT_SCR_BASE_SHIFT) << 11)
                        + (NNS3D_MAIN_BG_VRAM_BASE
                           + (((NNS3D_REG_DISPCNT_MAIN & GX_DISPCNT_SCR_STEP_MASK) >> GX_DISPCNT_SCR_STEP_SHIFT) << 16)));
}

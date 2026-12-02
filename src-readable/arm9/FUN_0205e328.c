// FUN_0205e328 - readable. matched: src/arm9/FUN_0205e328.c
/* Compute the main-engine BG1 character tile VRAM pointer from BG1CNT and DISPCNT. */
#include <psz_nns_g3d.h>

void *G2_GetBG1CharPtr(void)
{
    return NNS3D_TO_PTR((((NNS3D_REG_BG1CNT_MAIN & G2_BGCNT_CHAR_BASE_MASK) >> G2_BGCNT_CHAR_BASE_SHIFT) << 14)
                        + (NNS3D_MAIN_BG_VRAM_BASE
                           + (((NNS3D_REG_DISPCNT_MAIN & GX_DISPCNT_CHAR_STEP_MASK) >> GX_DISPCNT_CHAR_STEP_SHIFT) << 16)));
}

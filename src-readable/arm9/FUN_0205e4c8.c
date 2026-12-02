// FUN_0205e4c8 - readable. matched: src/arm9/FUN_0205e4c8.c
/* Program a 2D engine BLDCNT/BLDY register pair for brightness increase or decrease. */
#include <psz_nns_g3d.h>

void G2x_ChangeBlendBrightness(u32 reg_addr, s32 plane_mask, s32 brightness)
{
    if (brightness < 0) {
        NNS3D_REG_BLDCNT_AT(reg_addr) = NNS3D_U16_VAL(plane_mask | G2_BLDCNT_BRIGHT_DEC);
        NNS3D_REG_BLDY_AT(reg_addr) = NNS3D_U16_VAL(-brightness);
    } else {
        NNS3D_REG_BLDCNT_AT(reg_addr) = NNS3D_U16_VAL(plane_mask | G2_BLDCNT_BRIGHT_INC);
        NNS3D_REG_BLDY_AT(reg_addr) = NNS3D_U16_VAL(brightness);
    }
}

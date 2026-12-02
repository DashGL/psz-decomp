// FUN_0205e86c - readable. matched: src/arm9/FUN_0205e86c.c
/* Enable or disable 3D hardware fog and configure fog blend mode, slope, and depth offset. */
#include <psz_nns_g3d.h>

void G3X_SetFog(s32 enable, u32 fog_mode, u32 fog_slope, u32 fog_offset)
{
    if (enable) {
        NNS3D_REG_FOG_OFFSET = NNS3D_U16_VAL(fog_offset);
        NNS3D_REG_DISP3DCNT = NNS3D_U16_VAL((NNS3D_REG_DISP3DCNT & ~G3X_DISP3DCNT_FOG_MASK)
                                            | ((fog_slope << 8) | (fog_mode << 6) | G3X_DISP3DCNT_FOG_ENABLE));
    } else
        NNS3D_REG_DISP3DCNT = NNS3D_U16_VAL(NNS3D_REG_DISP3DCNT & G3X_DISP3DCNT_FOG_CLEAR_MASK);
}

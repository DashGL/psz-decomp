// FUN_0201d290 - readable. matched: src/arm9/FUN_0201d290.c
/* Enable or disable the fog flag bit on a model material resource by index. */
#include <psz_sdk_arm_v3.h>

void NNS_G3dMdlSetMdlFogEnableFlag(u8 *res_mdl, u32 mat_idx, u32 enable)
{
    NnsV3G3dMatResWord *mat = NNS_V3_G3D_MAT_WORD(NNS_V3_G3dGetMatByIdx(NNS_V3_G3dGetMatSet(res_mdl), mat_idx));

    if (enable)
        mat->poly_attr |= NNS_V3_G3D_MAT_FOG_BIT;
    else
        mat->poly_attr &= ~NNS_V3_G3D_MAT_FOG_BIT;
}

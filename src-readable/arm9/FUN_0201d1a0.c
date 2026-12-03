// FUN_0201d1a0 - readable. matched: src/arm9/FUN_0201d1a0.c
/* Set the polygon alpha field (bits 24..29) of a model material resource by index. */
#include <psz_sdk_arm_v3.h>

void NNS_G3dMdlSetMdlAlpha(u8 *res_mdl, u32 mat_idx, u32 alpha)
{
    NnsV3G3dMatResWord *mat = NNS_V3_G3D_MAT_WORD(NNS_V3_G3dGetMatByIdx(NNS_V3_G3dGetMatSet(res_mdl), mat_idx));

    mat->poly_attr = (mat->poly_attr & ~NNS_V3_G3D_MAT_ALPHA_MASK) | (alpha << NNS_V3_G3D_MAT_ALPHA_SHIFT);
}

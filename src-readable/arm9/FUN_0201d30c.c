// FUN_0201d30c - readable. matched: src/arm9/FUN_0201d30c.c
/* Read the polygon alpha field (bits 24..29) from a model material resource by index. */
#include <psz_sdk_arm_v3.h>

u32 NNS_G3dMdlGetMdlAlpha(u8 *res_mdl, u32 mat_idx)
{
    u8 *mat_set = NNS_V3_G3dGetMatSet(res_mdl);
    NnsV3G3dMatResWord *mat = NNS_V3_G3D_MAT_WORD(NNS_V3_G3dGetMatByIdx(mat_set, mat_idx));

    return (mat->poly_attr & NNS_V3_G3D_MAT_ALPHA_MASK) >> NNS_V3_G3D_MAT_ALPHA_SHIFT;
}

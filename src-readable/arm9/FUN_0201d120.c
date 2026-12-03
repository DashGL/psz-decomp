// FUN_0201d120 - readable. matched: src/arm9/FUN_0201d120.c
/* Set the 15-bit diffuse RGB color field of a model material resource by index. */
#include <psz_sdk_arm_v3.h>

void NNS_G3dMdlSetMdlDiff(u8 *res_mdl, u32 mat_idx, u32 diff_rgb)
{
    NnsV3G3dMatResWord *mat = NNS_V3_G3D_MAT_WORD(NNS_V3_G3dGetMatByIdx(NNS_V3_G3dGetMatSet(res_mdl), mat_idx));

    mat->diff_amb = (mat->diff_amb & ~NNS_V3_G3D_MAT_DIFF_MASK) | diff_rgb;
}

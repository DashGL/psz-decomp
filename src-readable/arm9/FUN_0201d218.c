// FUN_0201d218 - readable. matched: src/arm9/FUN_0201d218.c
/* Set the polygon ID field (bits 16..20) of a model material resource by index. */
#include <psz_sdk_arm_v3.h>

void NNS_G3dMdlSetMdlPolygonID(u8 *res_mdl, u32 mat_idx, u32 poly_id)
{
    NnsV3G3dMatResWord *mat = NNS_V3_G3D_MAT_WORD(NNS_V3_G3dGetMatByIdx(NNS_V3_G3dGetMatSet(res_mdl), mat_idx));

    mat->poly_attr = (mat->poly_attr & ~NNS_V3_G3D_MAT_POLYID_MASK) | (poly_id << NNS_V3_G3D_MAT_POLYID_SHIFT);
}

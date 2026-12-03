// FUN_02018984 - readable. matched: src/arm9/FUN_02018984.c
/* Compute the 4-byte aligned size required for a NitroSystem G3D animation object. */
#include <psz_sdk_arm_v2.h>

u32 NNS_G3dAnmObjCalcSizeRequired(const NnsV2G3dAnmHeader *anm_hdr, const NnsV2G3dResMdlInfo *mdl_info)
{
    if (!anm_hdr || !mdl_info)
        return 0;
    switch (anm_hdr->category0) {
    case NNS_G3D_ANM_CAT_MAT:
        return (mdl_info->num_mat * 2 + NNS_G3D_ANMOBJ_HEADER_SIZE) & ~3u;
    case NNS_G3D_ANM_CAT_JNT:
    case NNS_G3D_ANM_CAT_VIS:
        return (mdl_info->num_node * 2 + NNS_G3D_ANMOBJ_HEADER_SIZE) & ~3u;
    default:
        return 0;
    }
}

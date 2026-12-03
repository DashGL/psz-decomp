// FUN_0201d98c - readable. matched: src/arm9/FUN_0201d98c.c
/* Clamp a texture-pattern animation object's frame to its valid range and evaluate the track. */
#include <psz_sdk_arm_v2.h>

void NNSi_G3dAnmCalcNsbtp(void *mat_result, NnsV2G3dAnmObj *anm_obj, u32 data_idx)
{
    NnsV2G3dAnmHeader *anm_res = anm_obj->res_anm;
    fx32 cur_frame = anm_obj->frame;
    fx32 max_frame = anm_res->num_frame << FX32_SHIFT;

    if (cur_frame >= max_frame)
        cur_frame = max_frame - 1;
    else if (cur_frame < 0)
        cur_frame = 0;
    NNSi_G3dCalcTexPatResult(anm_res, data_idx, cur_frame, mat_result);
}

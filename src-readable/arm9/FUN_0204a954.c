// FUN_0204a954 - readable. matched: src/arm9/FUN_0204a954.c
/* Rotate a local offset vector by a 3x3 rotation matrix and add it to a base world position. */
#include <psz_stage_v5.h>

void FxMath_TransformOffsetVecV5(VecFx32 *out_pos, VecFx32 *base_pos, void *rot_mtx, VecFx32 *local_shift)
{
    MtxFx43 rot_m43;
    MtxFx43 xform_m43;
    VecFx32 final_pos;

    FX_V5_COPY33_TO_43(rot_mtx, &rot_m43);
    Mtx43_IdentityRawV5(&xform_m43);
    MTX_Concat43(&xform_m43, &rot_m43, &xform_m43);
    MTX_TransApply43(&xform_m43, &xform_m43, local_shift->x, local_shift->y, local_shift->z);
    vec3_set(&final_pos,
        xform_m43.m[3][0] + base_pos->x,
        xform_m43.m[3][1] + base_pos->y,
        xform_m43.m[3][2] + base_pos->z);
    *out_pos = final_pos;
}

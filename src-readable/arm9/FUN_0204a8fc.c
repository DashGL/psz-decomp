// FUN_0204a8fc - readable. matched: src/arm9/FUN_0204a8fc.c
/* Transform a local shift vector by a rotation matrix and add it to an anchor's world position. */
#include <psz_stage_v4.h>

void FxShiftAnchor_ComputeWorldPos(VecFx32 *out_pos, const FxShiftAnchorV4 *anchor, const void *rot_src, const VecFx32 *shift)
{
    MtxFx43 rot_mtx;
    MtxFx43 xform;
    VecFx32 world_pos;
    MTX_Copy33_(rot_src, &rot_mtx);
    MTX_Identity43_(&xform);
    MTX_Concat43(&xform, &rot_mtx, &xform);
    MTX_TransApply43(&xform, &xform, shift->x, shift->y, shift->z);
    vec3_set(&world_pos, anchor->pos.x + xform.m[3][0], anchor->pos.y + xform.m[3][1], anchor->pos.z + xform.m[3][2]);
    *out_pos = world_pos;
}

// FUN_020918b4 - readable. matched: src/arm9/FUN_020918b4.c
/* Construct a spline path interpolator and allocate its node, weight, and control-point buffers. */
#include <psz_ui_v7.h>

SplinePathObj *SplinePath_Ctor(SplinePathObj *path, void *owner, s32 count_a, s32 count_b, void *ext_a, void *ext_b)
{
    path->vtable = &g_SplinePathVtable;
    path->owner = owner;
    path->ctrl_pts_a = 0;
    path->ctrl_pts_b = 0;
    path->count_a = 0;
    path->count_b = 0;
    path->state_flags = 0;
    path->ext_pts_a = ext_a;
    path->ext_pts_b = ext_b;
    path->step_scale = SPLINE_DEFAULT_SCALE;
    path->elapsed = 0;
    path->node_table = 0;
    path->weight_table = 0;
    path->total_len = 0;
    if (count_a > 0)
        path->count_a = count_a;
    if (count_b > 0)
        path->count_b = count_b;
    if (count_a > 0 && count_b > 0) {
        path->node_table = PoolAlloc_Array(path->count_a, 8, 0, SplineNode_Init, 0);
        path->weight_table = UIV7_AS_PTR(void *, PoolAlloc_Array(path->count_b, 4, 0, 0, 0));
        if (path->weight_table) {
            for (s32 idx = 0; idx < path->count_b; idx++)
                path->weight_table[idx] = g_FxZeroConst;
        }
        if (!path->ext_pts_a)
            path->ctrl_pts_a = PoolAlloc_Array(count_a, 12, 0, 0, 0);
        if (!path->ext_pts_b)
            path->ctrl_pts_b = PoolAlloc_Array(count_b, 12, 0, 0, 0);
    }
    return path;
}

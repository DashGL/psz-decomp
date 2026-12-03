// FUN_02091aec - readable. matched: src/arm9/FUN_02091aec.c
/* Sum polyline segment lengths, compute the fixed-point step scale for duration, and rebuild spline segments. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 SplinePath_ComputeStepScale(SplinePathInterp *path)
{
    s32 total_dist;
    s32 out_scale;
    s32 inv_dur;

    if (path->point_count <= 0 || !path->points || path->duration <= 0 || !path->segment_buf)
        return 0;
    if (path->duration > 0) {
        total_dist = 0;
        VecFx32 *prev_pt = &g_Vec3ZeroConst;
        for (s32 idx = 0; idx < path->point_count; idx++) {
            VecFx32 *cur_pt = &path->points[idx];
            VecFx32 seg_delta = UiV7_Vec3Set(cur_pt->x - prev_pt->x, cur_pt->y - prev_pt->y, cur_pt->z - prev_pt->z);
            total_dist += UiV7_VecMag(&seg_delta);
            prev_pt = &path->points[idx];
        }
        inv_dur = SoftFloat_ToInt(path->duration > 0
            ? SoftFloat_Mul(FLOAT_HALF_BITS, SoftFloat_FromInt(path->duration << 12))
            : SoftFloat_Div(SoftFloat_FromInt(path->duration << 12), FLOAT_HALF_BITS));
        Fixed_DivByPtr(&out_scale, &total_dist, &inv_dur);
        path->step_scale = out_scale;
    }
    path->ready_flag = path->rebuild_segments();
    return path->ready_flag;
}

#ifdef __cplusplus
}
#endif

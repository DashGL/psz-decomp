// FUN_02091c20 - readable. matched: src/arm9/FUN_02091c20.c
/* Linearly interpolate a VecFx32 along a CurveSpline at sample_pos and write out_vec. */
#include <psz_msg_ui.h>

int CurveSpline_SampleVec3(CurveSpline *spline, VecFx32 *out_vec, int *sample_pos)
{
    VecFx32 blended, part_lo, part_hi;
    int seg_idx, weight_hi, offset, seg_span, weight_lo;
    s32 *knot_arr;

    if (!spline->points)
        return 0;
    seg_idx = 0;
    if (!CurveSpline_SearchSegment(spline, &seg_idx, sample_pos))
        return 0;
    knot_arr = spline->knots;
    {
        int knot_lo = knot_arr[seg_idx];

        seg_span = knot_arr[seg_idx + 1] - knot_lo;
        offset = *sample_pos - knot_lo;
    }
    Fx32_DivRatio(&weight_hi, &offset, &seg_span);
    {
        int next_idx = seg_idx + 1;

        CurveVec3_ScaleFx32(&part_hi, spline->points + next_idx, &weight_hi);
    }
    weight_lo = FX32_ONE - weight_hi;
    CurveVec3_ScaleFx32(&part_lo, spline->points + seg_idx, &weight_lo);
    blended.x = part_lo.x + part_hi.x;
    blended.y = part_lo.y + part_hi.y;
    blended.z = part_lo.z + part_hi.z;
    *out_vec = blended;
    return 1;
}

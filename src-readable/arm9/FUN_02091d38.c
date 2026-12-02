// FUN_02091d38 - readable. matched: src/arm9/FUN_02091d38.c
/* Binary-search a CurveSpline knot array for the interval containing *sample_key. */
#include <psz_msg_ui.h>

int CurveSpline_FindSegment(CurveSplineSearch *spline, int *out_seg, int *sample_key)
{
    int mid_idx, low_idx, high_idx;

    if (!spline->knots)
        return 0;
    low_idx = 0;
    high_idx = spline->knot_count - 2;
    while (low_idx <= high_idx) {
        s32 *knot_ptr;
        u32 below_lo;

        mid_idx = (low_idx + high_idx) / 2;
        knot_ptr = &spline->knots[mid_idx];
        below_lo = (*sample_key < knot_ptr[0]);
        if (below_lo)
            high_idx = mid_idx - 1;
        else {
            u32 below_hi = (*sample_key < knot_ptr[1]);

            if (below_hi) {
                *out_seg = mid_idx;
                return 1;
            }
            low_idx = mid_idx + 1;
        }
    }
    return 0;
}

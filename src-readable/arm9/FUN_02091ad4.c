// FUN_02091ad4 - readable. matched: src/arm9/FUN_02091ad4.c
/* Write a knot parameter into a CurveSpline knot array when knot_idx is within bounds. */
#include <psz_msg_ui.h>

void CurveSpline_SetKnot(CurveSpline *spline, int knot_idx, const u32 *param_ptr)
{
    s32 *knot_table;

    if (knot_idx < 0 || spline->param_count <= knot_idx)
        return;
    knot_table = spline->knots;
    if (knot_table)
        knot_table[knot_idx] = *param_ptr;
}

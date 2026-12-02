// FUN_02091ab0 - readable. matched: src/arm9/FUN_02091ab0.c
/* Store a key/value pair into a CurveSpline pair table when pair_idx is within bounds. */
#include <psz_msg_ui.h>

void CurveSpline_SetPair(CurveSpline *spline, int pair_idx, int key_val, const int *value_ptr)
{
    if (pair_idx < 0)
        return;
    if (spline->pair_count + 1 <= pair_idx)
        return;
    if (!spline->pairs)
        return;
    spline->pairs[pair_idx].key = key_val;
    spline->pairs[pair_idx].value = *value_ptr;
}

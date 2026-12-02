// FUN_0204cdf4 - readable. matched: src/arm9/FUN_0204cdf4.c
/* Invoke virtual slot 1 (deleting destructor) on a combo trail object through a triple null guard. */
#include <psz_stage_v4.h>

void ComboTrail_VirtualDelete(ComboTrailPosV4 *trail)
{
    STAGE_V4_TRIPLE_GUARD_VT(trail, 1);
}

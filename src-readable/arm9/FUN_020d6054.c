// FUN_020d6054 - readable. matched: src/arm9/FUN_020d6054.c
/* Advance all active NATNeg negotiators in reverse order, or tick once with NULL if empty. */
#include "psz_upper_v5.h"

void NatNeg_ThinkAll(void)
{
    s32 neg_idx;
    if (!g_NatNegList || !GsArray_GetLength(g_NatNegList)) {
        NatNeg_ThinkNegotiator(0);
        return;
    }
    for (neg_idx = GsArray_GetLength(g_NatNegList) - 1; neg_idx >= 0; neg_idx--)
        NatNeg_ThinkNegotiator(GsArray_Nth(g_NatNegList, neg_idx));
}

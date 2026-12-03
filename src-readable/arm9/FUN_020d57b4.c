// FUN_020d57b4 - readable. matched: src/arm9/FUN_020d57b4.c
/* Append a zero-initialized NATNeg negotiator slot to the global negotiator array. */
#include "psz_upper_v8.h"

NatNegNegotiator *NatNeg_AddNegotiator(void)
{
    s32 blank_slot[21] = {0};
    if (!g_NatNegList)
        g_NatNegList = Gs_ArrayNew(NATNEG_REC_SIZE, NATNEG_ARRAY_GROW, 0);
    Gs_ArrayAppend(g_NatNegList, blank_slot);
    return Gs_ArrayNth(g_NatNegList, Gs_ArrayLength(g_NatNegList) - 1);
}

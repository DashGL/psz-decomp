// FUN_020d5774 - readable. matched: src/arm9/FUN_020d5774.c
/* Search the NATNeg active negotiator array for an entry matching the given cookie. */
#include "psz_upper_v5.h"

NatNegNegotiator *NatNeg_FindNegotiator(s32 cookie)
{
    s32 entry_idx;
    if (!g_NatNegArray)
        return 0;
    for (entry_idx = 0; entry_idx < GsArray_GetLength(g_NatNegArray); entry_idx++) {
        NatNegNegotiator *entry = GsArray_Nth(g_NatNegArray, entry_idx);
        if (entry->cookie == cookie)
            return entry;
    }
    return 0;
}

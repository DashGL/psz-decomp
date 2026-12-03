// FUN_020d5808 - readable. matched: src/arm9/FUN_020d5808.c
/* Remove the given negotiator pointer from the active NATNeg negotiator array. */
#include "psz_upper_v5.h"

void NatNeg_RemoveNegotiator(void *target)
{
    s32 entry_idx;
    for (entry_idx = 0; entry_idx < GsArray_GetLength(g_NatNegArray); entry_idx++) {
        if (target == GsArray_Nth(g_NatNegArray, entry_idx)) {
            GsArray_DeleteAt(g_NatNegArray, entry_idx);
            return;
        }
    }
}

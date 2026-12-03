// FUN_020d5848 - readable. matched: src/arm9/FUN_020d5848.c
/* Free the global NATNeg negotiator array if allocated and clear its pointer. */
#include "psz_upper_v3.h"

void NatNeg_FreeNegotiateList(void)
{
    if (g_NatNegNegotiateList) {
        GsArray_Free(g_NatNegNegotiateList);
        g_NatNegNegotiateList = 0;
    }
}

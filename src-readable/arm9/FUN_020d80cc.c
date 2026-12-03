// FUN_020d80cc - readable. matched: src/arm9/FUN_020d80cc.c
/* Free the shared ServerBrowsing key string table if it exists and has zero remaining entries. */
#include "psz_upper_v3.h"

void SbServer_CleanupKeyTable(void *receiver)
{
    if (g_SbKeyTablePtrs[2] && !GsTable_Count(g_SbKeyTablePtrs[2])) {
        GsTable_Free(g_SbKeyTablePtrs[2]);
        g_SbKeyTablePtrs[2] = 0;
    }
}

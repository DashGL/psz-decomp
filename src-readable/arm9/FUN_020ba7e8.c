// FUN_020ba7e8 - readable. matched: src/arm9/FUN_020ba7e8.c
/* Clear the primary heap slot word in the global HeapManager. */
#include <psz_engine.h>

void HeapMgr_ClearPrimary(void)
{
    g_HeapMgr_DAT.primary_slot = 0;
}

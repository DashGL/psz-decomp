// FUN_020e1624 - readable. matched: src/arm9/FUN_020e1624.c
/* Find the first unused slot in the 32-entry DWC connection pointer table. */
#include "psz_upper_v4.h"

s32 DwcConn_FindFreeSlot(void)
{
    void **slot = g_DwcConnTable;
    s32 index = 0;
    do {
        if (!*slot)
            return index;
        slot++;
        index++;
    } while (index < DWC_CONN_MAX_SLOTS);
    return -1;
}

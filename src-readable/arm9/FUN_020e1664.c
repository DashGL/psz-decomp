// FUN_020e1664 - readable. matched: src/arm9/FUN_020e1664.c
/* Return a pointer to the indexed entry in the DWC AID table. */
#include "psz_upper_v1.h"

s32 *DwcTransport_GetAidSlot(s32 index)
{
    return &g_DwcAidTable[index];
}

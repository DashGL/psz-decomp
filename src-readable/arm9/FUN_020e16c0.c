// FUN_020e16c0 - readable. matched: src/arm9/FUN_020e16c0.c
/* Return a pointer to the indexed 8-byte entry in the DWC connection slot table. */
#include "psz_upper_v1.h"

DwcConnSlot *DwcTransport_GetConnSlot(s32 index)
{
    return &g_DwcConnSlotTable[index];
}

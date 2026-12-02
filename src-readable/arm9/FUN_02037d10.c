// FUN_02037d10 - readable. matched: src/arm9/FUN_02037d10.c
/* Return 1 when a ResAnimSlot holds a non-null resource buffer. */
#include <psz_resmgr.h>

int ResAnimSlot_IsOccupied(ResAnimSlot *slot)
{
    if (slot->resource_buf)
        return 1;
    return 0;
}

// FUN_02033b68 - readable. matched: src/arm9/FUN_02033b68.c
/* Return the first parsed NNSG3dResMdl from a ResModelSlot's NSBMD buffer. */
#include <psz_resmgr.h>

void *ResModelSlot_GetNnsMdl(ResModelSlot *slot)
{
    if (slot->resource_buf)
        return NnsResMdl_GetFirst(slot->resource_buf);
    return 0;
}

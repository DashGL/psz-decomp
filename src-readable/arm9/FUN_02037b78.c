// FUN_02037b78 - readable. matched: src/arm9/FUN_02037b78.c
/* Return 1 when a ResModelSlot holds a parsed NNSG3dResMdl pointer. */
#include <psz_resmgr.h>

int ResModelSlot_IsOccupied(ResModelSlot *slot)
{
    if (slot->nns_res_mdl)
        return 1;
    return 0;
}

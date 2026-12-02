// FUN_020c27f4 - readable. matched: src/arm9/FUN_020c27f4.c
/* Mark the 2D resource manager canceled and free three resource buffer slots. */
#include <psz_engine_v5.h>

void G2dResMgr_CancelAndFreeSlots(G2dResMgrOwner *mgr, void **slot_bufs)
{
    mgr->canceled = 1;
    ENG5_SAFE_FREE_ARRAY_2X(slot_bufs[0]);
    ENG5_SAFE_FREE_ARRAY_2X(slot_bufs[1]);
    ENG5_SAFE_FREE_ARRAY_2X(slot_bufs[2]);
}

// FUN_020c2608 - readable. matched: src/arm9/FUN_020c2608.c
/* Return 1 when both character and palette resources for a 2D slot handle are ready. */
#include <psz_engine_v4.h>

s32 G2dResMgr_IsSlotReady(G2dResMgr *mgr, s32 handle)
{
    G2dResSlot *entry = mgr->slots[handle];

    if (entry->char_ready && entry->pltt_ready)
        return 1;
    return 0;
}

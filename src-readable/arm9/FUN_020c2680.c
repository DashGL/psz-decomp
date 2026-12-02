// FUN_020c2680 - readable. matched: src/arm9/FUN_020c2680.c
/* Look up an active 2D resource node by handle, returning 0 for invalid or vacant slots. */
#include <psz_engine_v5.h>

s32 G2dResMgr_FindNode(G2dResMgrTable *mgr, s32 handle)
{
    G2dResSlotRecord *record;

    if (handle == G2D_RES_HANDLE_INVALID)
        return 0;
    record = mgr->slots[handle];
    if (record->active_id == G2D_RES_HANDLE_INVALID)
        return 0;
    return record->node_ptr;
}

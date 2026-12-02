// FUN_020983f8 - readable. matched: src/arm9/FUN_020983f8.c
/* Return the first header word of the selected non-null AI slot (0..4), or -1 if absent. */
#include <psz_net_ext.h>

s32 NpcAiMgr_GetSlotHeaderWord(NpcAiMgr *ai_mgr, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < NPC_SLOT_COUNT) {
        s32 *header_ptr = ai_mgr->slot_headers[slot_idx];

        if (header_ptr)
            return *header_ptr;
    }
    return -1;
}

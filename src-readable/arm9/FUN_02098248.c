// FUN_02098248 - readable. matched: src/arm9/FUN_02098248.c
/* Return the slot data word at +0x50 for a valid slot index (0..4), or 0 if out of range. */
#include <psz_net_ext.h>

u32 NpcAiMgr_GetSlotData(NpcAiMgr *ai_mgr, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < NPC_SLOT_COUNT)
        return NET_EXT_SLOT_DATA_AT(ai_mgr, slot_idx);
    return 0;
}

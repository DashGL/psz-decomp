// FUN_02098ee8 - readable. matched: src/arm9/FUN_02098ee8.c
/* Try alternate then primary slot queries on the linked AI manager, returning 1 on first hit. */
#include <psz_net_ext.h>

s32 NpcState_TryQueryLinkedSlot(NpcStateNode *node, void *out_buf)
{
    if (node->link) {
        if (NpcAiMgr_QuerySlotAlt(node->link->ai_mgr, node->link->slot_key, out_buf))
            return 1;
        if (NpcAiMgr_QuerySlotData(node->link->ai_mgr, node->link->slot_key, out_buf))
            return 1;
    }
    return 0;
}

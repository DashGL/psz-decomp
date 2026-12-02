// FUN_02098ed0 - readable. matched: src/arm9/FUN_02098ed0.c
/* Query the linked AI manager slot data into the caller's output buffer if linked. */
#include <psz_net_ext.h>

s32 NpcState_QueryLinkedSlot(NpcStateNode *node, void *out_buf)
{
    NpcStateLink *link_ref = node->link;

    if (link_ref)
        return NpcAiMgr_QuerySlotData(link_ref->ai_mgr, link_ref->slot_key, out_buf);
    return 0;
}

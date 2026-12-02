// FUN_02098f20 - readable. matched: src/arm9/FUN_02098f20.c
/* Probe whether the NPC state node has an active linked slot using a scratch 3-word buffer. */
#include <psz_net_ext.h>

s32 NpcState_HasLinkedSlot(NpcStateNode *node)
{
    s32 scratch_buf[3];

    return NpcState_QueryLinkedSlot(node, scratch_buf);
}

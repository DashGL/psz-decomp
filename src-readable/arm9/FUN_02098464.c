// FUN_02098464 - readable. matched: src/arm9/FUN_02098464.c
/* Zero both target counters and reset all four target vector slots to the global zero vector. */
#include <psz_net_ext.h>

extern u8 g_NpcZeroVec3[];

void NpcAiMgr_ResetTargetSlots(NpcAiMgr *ai_mgr)
{
    s32 slot_idx;

    ai_mgr->target_count_a = 0;
    ai_mgr->target_count_b = 0;
    for (slot_idx = 0; slot_idx < NPC_TARGET_SLOT_COUNT; slot_idx++)
        ai_mgr->target_slots[slot_idx] = NET_EXT_ZERO_VEC3_VAL(g_NpcZeroVec3);
}

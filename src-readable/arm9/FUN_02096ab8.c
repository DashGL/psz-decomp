// FUN_02096ab8 - readable. matched: src/arm9/FUN_02096ab8.c
/* Restore full HP for all active NPC party members and run the three AI synchronization passes. */
#include <psz_ui_v4.h>

void NpcPartyMgr_RestoreAllAndSyncAi(NpcPartyMgr *mgr)
{
    s32 member_idx;

    for (member_idx = 0; member_idx < mgr->member_count; member_idx++) {
        NetPlayerActor *member_actor = FieldActor_FindById(mgr->members[member_idx].actor_id);

        if (member_actor)
            NetPlayerActor_ReviveOrRestoreHp(member_actor, NET_PLAYER_REVIVE_FULL);
    }
    if (mgr->ai_mgr) {
        NpcAiMgr_SyncPassA(mgr->ai_mgr);
        NpcAiMgr_SyncPassB(mgr->ai_mgr);
        NpcAiMgr_SyncPassC(mgr->ai_mgr);
    }
}

// FUN_02085090 - readable. matched: src/arm9/FUN_02085090.c
/* Despawn all active party member actors in the global PartyMgr and clear its active flag bit. */
#include <psz_gameplay_v2.h>

void PartyMgr_ClearAllActors(void)
{
    s32 slot_idx;
    if (g_PartyMgr) {
        for (slot_idx = 0; slot_idx < PARTY_SLOT_COUNT; slot_idx++) {
            PartyMgrGlobal *party_mgr = g_PartyMgr;
            void *member_actor = party_mgr->members[slot_idx].actor;
            if (member_actor) {
                if (party_mgr->cur_member_id == party_mgr->members[slot_idx].member_id)
                    Gp2_LocalPlayerDespawn();
                else
                    Gp2_PartyActorDespawn(member_actor);
                g_PartyMgr->members[slot_idx].actor = 0;
                g_PartyMgr->members[slot_idx].active_flag = 0;
            }
        }
        g_PartyMgr->flags &= ~PARTY_FLAG_ACTIVE_BIT;
    }
}

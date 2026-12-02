// FUN_02085488 - readable. matched: src/arm9/FUN_02085488.c
/* Update a party member slot's pause state, propagating to its actor and adjusting active count. */
#include <psz_gameplay_v5.h>

s32 PartyMgr_SetMemberPaused(s32 slot_idx, s32 paused_state)
{
    if (g_PartyMgr && slot_idx >= 0 && slot_idx < PARTY_MAX_SLOTS &&
        paused_state != g_PartyMgr->pause_slots[slot_idx].paused) {
        void *member_actor;

        g_PartyMgr->pause_slots[slot_idx].paused = GP5_AS_U8(paused_state);
        member_actor = g_PartyMgr->pause_slots[slot_idx].actor;
        if (member_actor) {
            switch (paused_state) {
            case 0:
                PlayerActor_SetPaused(member_actor, 0);
                GP5_PARTY_ACTIVE_COUNT(g_PartyMgr)++;
                return 1;
            case 1:
                PlayerActor_SetPaused(member_actor, 1);
                GP5_PARTY_ACTIVE_COUNT(g_PartyMgr)--;
                return 1;
            }
        }
    }
    return 0;
}

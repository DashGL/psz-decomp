// FUN_020a3164 - readable. matched: src/arm9/FUN_020a3164.c
/* Check all 4 party slots for warp trigger activation, begin warp on eligible actors, and latch their positions. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void PartyWarp_CheckAndLatch(G8PartyWarpMgr *mgr)
{
    G8WarpActor *actor;
    for (int slot_idx = 0; slot_idx <= 3; slot_idx++) {
        if (!mgr->latched[slot_idx] && G8Warp_IsSlotTriggered(mgr->zone_ctx, slot_idx)) {
            actor = G8_AS_WARP_ACTOR(G8Actor_FindById(G8Roster_GetActorId(g_G8PartyRoster, slot_idx)));
            if (actor && G8Actor_IsReadyForWarp(actor) && actor->actor_state != G8_WARP_STATE_EXCLUDED) {
                if (slot_idx == G8NetMode_GetLocalSlot(g_G8NetModeState))
                    G8StageInput_SetLock(1);
                G8Actor_BeginWarp(actor);
                actor->on_warp_latched();
                G8PartyHud_SetWarpReady(slot_idx, 1);
                VecFx32 cur_pos = actor->pos;
                if (slot_idx < G8_PARTY_SLOT_COUNT) {
                    mgr->saved_pos[slot_idx].x = cur_pos.x;
                    mgr->saved_pos[slot_idx].y = cur_pos.y;
                    mgr->saved_pos[slot_idx].z = cur_pos.z;
                    mgr->latched[slot_idx] = 1;
                }
            }
        }
    }
}

#ifdef __cplusplus
}
#endif

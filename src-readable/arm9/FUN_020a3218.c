// FUN_020a3218 - readable. matched: src/arm9/FUN_020a3218.c
/* Release all locked player slots held by a boss-gate controller and unlock local UI controls. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageBossGate_ReleasePlayers(BossGateLockHolder *holder)
{
    s32 ply_idx;

    for (ply_idx = 0; ply_idx <= 3; ply_idx++) {
        if (ply_idx < PARTY_STATUS_PLAYERS && holder->locked_players[ply_idx]) {
            BossGatePlayerActor *ply_actor = UIV7_AS_PTR(BossGatePlayerActor,
                PlayerSlot_GetActor(PlayerMgr_GetSlot(g_PlayerMgrInstance, ply_idx)));
            if (ply_actor) {
                if (ply_idx == PartyNet_GetLocalIndex(&g_PartyNetSession))
                    FieldUi_SetControlLock(1);
                ply_actor->release_lock();
                holder->locked_players[ply_idx] = 0;
            }
        }
    }
}

#ifdef __cplusplus
}
#endif

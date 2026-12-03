// FUN_0206fa64 - readable. matched: src/arm9/FUN_0206fa64.c
/* Revive a player actor with heal_amount HP, emit the heal popup and SFX when downed, clear KO flags, and reset state. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void PlayerActor_Revive(G8RevivePlayerActor *player, int heal_amount)
{
    if (!G8Unit_IsBusy(player)) {
        G8Actor_PlayAnim(player, 0x0b, player->next_chain, 0);
        G8Actor_ResetAnimPhase(player, 0);
        player->combo_id = 0x0b;
        if (G8Actor_IsDowned(player)) {
            G8StageTimer_Schedule(1, G8_AS_VOID_PTR(G8Player_OnReviveTimer), player, 0);
            VecFx32 popup_pos = player->pos;
            G8PopupSpawnReq req;
            popup_pos.y = FX32_ONE;
            G8PopupReq_Init(&req);
            req.kind = 1;
            req.duration = 0x0a;
            req.value = heal_amount;
            G8Vec3_CopyFromPtr(&req.pos, &popup_pos);
            G8PopupMgr_Push(G8PopupMgr_GetInstance(), &req);
            G8Sound_PlayGlobalSfx(1, 0x11, -1, 0, 0);
        }
        player->revive_hp = G8_AS_S16(heal_amount);
        player->set_action_state(0x6e, 0, 0);
        player->action_flags &= ~0x20u;
        player->action_flags &= ~0x40u;
        player->action_flags &= ~1u;
        player->action_flags &= ~4u;
        player->actor_state = 0;
        if (!G8Cutscene_IsActive())
            player->on_revive_hud();
        if (G8GlobalEventMgr_Get()->current_event_id == 7)
            G8GlobalEventMgr_Test(G8GlobalEventMgr_Get(), 0, 1);
    }
}

#ifdef __cplusplus
}
#endif

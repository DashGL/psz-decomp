// FUN_0206f93c - readable. matched: src/arm9/FUN_0206f93c.c
/* Transition a player actor into defeat/KO state, sync render position, emit negative damage popup, and set KO flags. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void PlayerActor_EnterDefeat(G8DefeatPlayerActor *player, int dmg_amount, int instant_ko)
{
    G8Actor_ClearCombatBuffs(player);
    G8PartyHud_SetWarpReady(player->actor_id, 1);
    G8Actor_ResetKnockback(player);
    player->on_enter_defeat();
    if (player->actor_state == 0x0f || player->actor_state == 0x0c) {
        G8Vec3_CopyFromPtr(&player->render_pos, &player->world_pos);
        if (player->anim_ctrl)
            G8AnimCtrl_SetPosition(player->anim_ctrl, player->render_pos.x,
                                   player->render_pos.y, player->render_pos.z);
    }
    if (instant_ko)
        G8Actor_PlayDeathAnim(player, 0x0a, player->next_chain, 0);
    else {
        G8Actor_PlayAnim(player, 9, player->next_chain, 0);
        G8Unit_SetSubState(player, 0x0a);
    }
    if (G8Party_IsMemberValid(player->actor_id) && dmg_amount && !instant_ko) {
        VecFx32 popup_pos = player->world_pos;
        G8PopupSpawnReq req;
        popup_pos.y = FX32_ONE;
        G8PopupReq_Init(&req);
        req.kind = 0;
        req.duration = 0x0a;
        req.value = -dmg_amount;
        G8Vec3_CopyFromPtr(&req.pos, &popup_pos);
        G8PopupMgr_Push(G8PopupMgr_GetInstance(), &req);
    }
    player->hp_delta = 0;
    player->guard_timer = 0;
    player->state_flag_14b = 0;
    player->action_flags |= 1u;
    player->action_flags |= 4u;
    if (!G8Unit_IsBusy(player))
        player->actor_state = 0x0e;
}

#ifdef __cplusplus
}
#endif

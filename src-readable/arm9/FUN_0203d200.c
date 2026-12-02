// FUN_0203d200 - readable. matched: src/arm9/FUN_0203d200.c
/* Revive a downed player actor with full, half, or 1 HP, reset camera state, and update quest HUD. */
#include <psz_stage_v4.h>

void PlayerActor_HandleReviveAction(PlayerActorV4 *actor, s32 revive_kind)
{
    if (actor->special_state == PLAYER_SPECIAL_STATE_REVIVE) {
        u32 player_id = actor->actor_id;
        s32 heal_hp = actor->max_hp;
        void *res_mgr;
        if (revive_kind == PLAYER_REVIVE_KIND_HALF)
            heal_hp /= 2;
        else if (revive_kind == PLAYER_REVIVE_KIND_ONE_HP)
            heal_hp = 1;
        CombatHit_SubmitV4(actor->net_sync_ctx, player_id, STAGE_V4_S16(heal_hp), 0, 5);
        res_mgr = g_ResMgrV4;
        if (res_mgr)
            StageCamera_SetParamV4(res_mgr, 0, 0);
        if (QuestSceneFlow_GetInstanceV4()->cur_state == PLAYER_QUEST_FLOW_FIELD)
            QuestSceneFlow_RequestStateV4(QuestSceneFlow_GetInstanceV4(), 0, 1);
        if (revive_kind != PLAYER_REVIVE_KIND_FULL)
            PlayerMagHud_UpdateSlotV4(PLAYER_MAG_HUD_EVENT_REVIVE);
    }
}

// FUN_02070650 - readable. matched: src/arm9/FUN_02070650.c
/* Refill HP/PP on level-up, display the recovery popup, play SE, and schedule follow-up. */
#include <psz_gameplay_v5.h>

void PlayerActor_ShowLevelUpRecovery(PlayerActor *actor)
{
    VecFx32 popup_pos;
    PopupRequest req;
    u16 *live_stats = actor->live_stats;
    PlayerHpPpPair *cur_pair = GP5_PLAYER_HP_PP(actor);
    s32 heal_amount;
    s32 popup_kind;

    popup_pos = actor->pos;
    popup_pos.y = FX32_ONE;
    heal_amount = 0;
    popup_kind = POPUP_KIND_HP_RECOVER;
    if (cur_pair->hp < live_stats[6])
        heal_amount = live_stats[6] - cur_pair->hp;
    else if (cur_pair->pp < live_stats[7]) {
        heal_amount = live_stats[7] - cur_pair->pp;
        popup_kind = POPUP_KIND_PP_RECOVER;
    }
    if (PlayerActor_IsVisible(actor)) {
        PopupRequest_Init(&req);
        req.duration = POPUP_DEFAULT_DURATION;
        req.kind = popup_kind;
        req.amount = heal_amount;
        Vec3_Assign(&req.pos, &popup_pos);
        DamagePopupMgr_Enqueue(DamagePopupMgr_GetInstance(), &req);
    }
    cur_pair->hp = live_stats[6];
    cur_pair->pp = live_stats[7];
    Sound_PlaySe(1, 17, -1, 0, 0);
    FieldTimer_Schedule(10, PlayerActor_LevelUpFollowup, actor, 0);
}

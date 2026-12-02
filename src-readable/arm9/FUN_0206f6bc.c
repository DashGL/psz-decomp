// FUN_0206f6bc - readable. matched: src/arm9/FUN_0206f6bc.c
/* Restore player HP and PP clamped to current maximums and enqueue a floating recovery popup. */
#include <psz_gameplay_v5.h>

void PlayerActor_RecoverHpPp(PlayerActor *actor, s32 hp_delta, s32 pp_delta)
{
    PlayerStatSnapshot snap;
    VecFx32 popup_pos;
    PopupRequest req;
    s32 max_hp = 0;
    s32 max_pp = 0;
    s32 popup_kind;
    s32 popup_amount;

    if (PlayerActor_IsIncapacitated(actor))
        return;
    PlayerActor_BuildStatSnapshot(&snap, actor->stat_block);
    max_hp = snap.max_hp;
    max_pp = snap.max_pp;
    actor->cur_hp += hp_delta;
    if (actor->cur_hp > max_hp)
        actor->cur_hp = max_hp;
    actor->cur_pp += pp_delta;
    if (actor->cur_pp > max_pp)
        actor->cur_pp = max_pp;
    if (PlayerActor_IsVisible(actor)) {
        popup_pos = actor->pos;
        popup_pos.y = FX32_ONE;
        if (hp_delta >= pp_delta) {
            popup_kind = POPUP_KIND_HP_RECOVER;
            popup_amount = hp_delta;
        } else {
            popup_kind = POPUP_KIND_PP_RECOVER;
            popup_amount = pp_delta;
        }
        PopupRequest_Init(&req);
        req.duration = POPUP_DEFAULT_DURATION;
        req.kind = popup_kind;
        req.amount = popup_amount;
        Vec3_Assign(&req.pos, &popup_pos);
        DamagePopupMgr_Enqueue(DamagePopupMgr_GetInstance(), &req);
    }
}

// FUN_0206f670 - readable. matched: src/arm9/FUN_0206f670.c
/* Submit a miss damage popup above an active local player actor's position. */
#include <psz_field_ai.h>

void PlayerAction_SpawnMissPopup(FieldPlayerActor *actor)
{
    if (PartyMgr_GetSlotByPlayerId(actor->player_id) == 1) {
        VecFx32 popup_pos = actor->pos;
        DamagePopupRequest req;

        popup_pos.y = DAMAGE_POPUP_HEIGHT_FX;
        DamagePopupReq_Init(&req);
        req.kind = DAMAGE_POPUP_KIND_MISS;
        req.duration = DAMAGE_POPUP_MISS_DURATION;
        req.amount = 0;
        VecFx32_Assign(&req.pos, &popup_pos);
        DamagePopupMgr_Submit(DamagePopupMgr_GetInstance(), &req);
    }
}

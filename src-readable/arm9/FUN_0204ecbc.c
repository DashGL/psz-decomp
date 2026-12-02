// FUN_0204ecbc - readable. matched: src/arm9/FUN_0204ecbc.c
/* Apply a recovery item to an actor if HP/PP is not capped, playing either item-use or error SFX. */
#include <psz_stage_v5.h>

void BattleItem_UseRecoveryItemV5(s32 actor_id, u8 *item_rec)
{
    PlayerActorV5 *actor = PartyMgr_GetActorByIdV5(actor_id);

    if (actor) {
        VecFx32 sfx_pos;
        u32 item_kind = item_rec[2];
        s32 is_capped = 0;

        if (STAGE_V5_IS_EQ_BOOL(ActorId_GetPartyKindV5(actor_id), 1)) {
            switch (item_kind) {
            case 0:
            case 1:
            case 2:
                is_capped = PlayerActor_IsHpFullV5(actor);
                break;
            case 3:
            case 4:
            case 5:
                is_capped = PlayerActor_IsPpFullV5(actor);
                break;
            }
        }
        if (!is_capped) {
            BattleItem_ApplyEffectV5(actor_id, item_rec);
            vec3_copy(&sfx_pos, &actor->pos);
            FxAudio_Play3DV5(1, 17, &sfx_pos, STAGE_V5_HANDLE_NONE);
        } else
            FxAudio_Play2DV5(0, 5, STAGE_V5_HANDLE_NONE, 0, 0);
    }
}

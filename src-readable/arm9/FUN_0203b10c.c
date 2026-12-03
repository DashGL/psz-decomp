// FUN_0203b10c - readable. matched: src/arm9/FUN_0203b10c.c
/* Trigger weapon attack swing SFX and hit-flash state changes when the player's model animation crosses timing frames. */
#include "psz_game_v9.h"

static inline s32 g9_has_special_atk_flag(G9AnimTriggerPlayer *actor)
{
    return G9_ENUM_BOOL(actor->action_flags & G9_ACTION_FLAG_SPECIAL_ATK);
}

void Player_StepAttackAnimEvents(G9AnimTriggerPlayer *actor)
{
    G9AnimEventTiming *timing = G9_AS_ANIM_EVENT_TIMING(G9Player_GetWeaponPartData(actor, actor->weapon_slot));
    s32 cur_frame, sfx_flag;
    if (!timing || !actor->model_obj)
        return;
    cur_frame = G9Model_GetAnimFrame(actor->model_obj, 0);
    if (cur_frame >= (G9_AS_S32(timing->sfx_frame) << FX32_SHIFT) && actor->sfx_pending == 1) {
        G9ItemStatRecord eq_item;
        s32 sfx_ids[3];
        VecFx32 sfx_pos, tip_copy, tip_raw;
        s16 screen_pos[2];
        G9ItemKey4 key_a, key_b;
        if (!G9Inventory_GetEquippedRec(actor->inv_ctx, &eq_item)) {
            G9ItemRec_Normalize(&eq_item);
            eq_item.key[0] = 0;
            eq_item.key[1] = 0;
        }
        sfx_flag = 0;
        key_a = G9_AS_ITEM_KEY4(eq_item);
        if (G9ItemKey_HasSubKind(&key_a, G9_WEAPON_SUB_SPECIAL_SFX) && g9_has_special_atk_flag(actor))
            sfx_flag = 1;
        G9WeaponSfx_Resolve(sfx_ids, G9_AS_U32(actor->actor_id), &eq_item, sfx_flag);
        vec3_copy(&sfx_pos, &actor->pos);
        key_b = G9_AS_ITEM_KEY4(eq_item);
        if (G9ItemKey_HasSubKind(&key_b, G9_WEAPON_SUB_TIP_POS)) {
            G9WeaponObjPair *weapon_pair = actor->weapon_obj;
            if (weapon_pair && weapon_pair->primary_mdl) {
                G9WeaponMdl_GetTipPos(&tip_raw, weapon_pair->primary_mdl);
                vec3_copy(&tip_copy, &tip_raw);
                sfx_pos = tip_copy;
            }
        }
        G9ScreenProj_Project(screen_pos, G9ScreenProj_GetInstance(), &sfx_pos, 0);
        if (actor->action_state == G9_ATTACK_STATE_ALT_SFX)
            G9Sound_PlayAtScreenPos(sfx_ids[0], sfx_ids[2], screen_pos[0], screen_pos[1], actor->actor_id);
        else
            G9Sound_PlayAtScreenPos(sfx_ids[0], sfx_ids[1], screen_pos[0], screen_pos[1], actor->actor_id);
        actor->sfx_pending = 0;
    }
    if (cur_frame >= (G9_AS_S32(timing->flash_frame) << FX32_SHIFT) && actor->flash_pending == 1) {
        u32 slot = actor->weapon_slot;
        if (slot - 7 <= 2)
            G9Player_SetHitFlash(actor, 1);
        else if (slot - 14 <= 4)
            G9Player_SetHitFlash(actor, 0);
        actor->flash_pending = 0;
    }
}

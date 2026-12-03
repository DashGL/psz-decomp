// FUN_0203d7b8 - readable. matched: src/arm9/FUN_0203d7b8.c
/* Trigger normal attack when unblocked, attach weapon-part trail hooks for eligible categories, and face locked target. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Player_TriggerNormalAttack(G9PlayerComboActorPtr *actor, u32 yaw, void *action_ctx)
{
    u32 lock_pos[3], part_idx;
    s32 weapon_cat;
    G9WeaponPartTable *parts;
    actor->facing_yaw = G9_AS_U16(yaw);
    if (actor->action_state == G9_ACTION_STATE_COMBO_A || G9Player_IsActionBlocked(actor))
        return;
    G9FieldUnit_BeginAttack(actor, yaw, action_ctx);
    weapon_cat = actor->weapon_category;
    parts = G9_AS_PART_TABLE(G9Player_GetWeaponPartData(actor, actor->weapon_slot));
    actor->combo_pending = 0;
    if (parts && (!G9_ENUM_BOOL(weapon_cat >= G9_WEAPON_CAT_RANGE_MIN && weapon_cat <= G9_WEAPON_CAT_RANGE_MAX)
                  || weapon_cat == G9_WEAPON_CAT_SPECIAL)) {
        for (part_idx = 0; part_idx < G9_WEAPON_PART_SLOTS; part_idx++)
            if (parts->part_ids[part_idx] != G9_WEAPON_PART_NONE)
                G9Player_AttachPartHook(actor, part_idx, G9_AS_VOID_PTR(G9WeaponTrail_DefaultHook));
    }
    if (!actor->IsAutoAimDisabled() && actor->QueryLockTargetPos(lock_pos, action_ctx) == 1)
        G9FieldUnit_FaceTargetPos(actor, lock_pos);
}

#ifdef __cplusplus
}
#endif

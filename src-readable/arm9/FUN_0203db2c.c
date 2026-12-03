// FUN_0203db2c - readable. matched: src/arm9/FUN_0203db2c.c
/* Trigger a heavy/PA attack if weapon equipment is unlocked, attach part-0 hook, and auto-face the locked target. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Player_TriggerHeavyAttack(G9PlayerComboActorU32 *actor, u32 yaw, u32 action_arg)
{
    u32 lock_pos[3];
    G9WeaponEquipHolder *equip = actor->equip_holder;
    G9WeaponPartTable *parts;
    if (!equip || !equip->weapon_state || G9WeaponEquip_IsLocked(equip->weapon_state))
        return;
    actor->facing_yaw = G9_AS_U16(yaw);
    if (actor->action_state == G9_ACTION_STATE_COMBO_A || G9Player_IsActionBlocked(actor))
        return;
    actor->BeginHeavyAttack(yaw, action_arg);
    parts = G9_AS_PART_TABLE(G9Player_GetWeaponPartData(actor, actor->weapon_slot));
    actor->combo_pending = 0;
    if (parts && parts->part_ids[0] != G9_WEAPON_PART_NONE)
        G9Player_AttachPartHook(actor, 0, g_G9HeavyAttackHookAddr);
    if (!actor->IsAutoAimDisabled() && actor->QueryLockTargetPos(lock_pos, action_arg) == 1)
        G9FieldUnit_FaceTargetPos(actor, lock_pos);
}

#ifdef __cplusplus
}
#endif

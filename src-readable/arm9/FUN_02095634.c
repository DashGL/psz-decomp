// FUN_02095634 - readable. matched: src/arm9/FUN_02095634.c
/* Start combo attack stage C when in attack state 10 and register active combo hit callbacks. */
#include <psz_ui_v4.h>

void NetPlayerActor_StartAttackC(NetPlayerActor *actor, u16 attack_yaw, s32 attack_arg)
{
    PlayerAttackMotionDesc *motion_desc;
    u32 slot_idx;

    actor->facing_yaw = attack_yaw;
    if (actor->actor_state == NET_ACTOR_STATE_ATTACK_B && !PlayerActor_IsActionLocked(actor)) {
        PlayerCombat_StartComboC(actor, attack_yaw, attack_arg);
        motion_desc = PlayerActor_GetAttackDesc(actor, actor->attack_id);
        if (motion_desc && NetPlayerActor_CanChainCombo(actor))
            for (slot_idx = 0; slot_idx < NET_PLAYER_COMBO_SLOT_COUNT; slot_idx++)
                if (motion_desc->combo_slots[slot_idx] != NET_PLAYER_COMBO_SLOT_EMPTY)
                    PlayerActor_RegisterComboHook(actor, slot_idx, NetPlayerActor_OnComboHit);
    }
}

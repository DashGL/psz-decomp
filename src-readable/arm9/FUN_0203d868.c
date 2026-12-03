// FUN_0203d868 - readable. matched: src/arm9/FUN_0203d868.c
/* Trigger combo-A attack if the player is in state 9 and unblocked, bind hitboxes, and auto-face the locked target. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Player_TriggerComboA(G9PlayerComboActorU32 *actor, u32 yaw, u32 action_arg)
{
    u32 lock_pos[3];
    actor->facing_yaw = G9_AS_U16(yaw);
    if (actor->action_state == G9_ACTION_STATE_COMBO_A && !G9Player_IsActionBlocked(actor)) {
        G9FieldUnit_BeginComboA(actor, yaw, action_arg);
        G9Player_BindComboAHitboxes(actor);
        if (!actor->IsAutoAimDisabled()) {
            if (actor->QueryLockTargetPos(lock_pos, action_arg) == 1)
                G9FieldUnit_FaceTargetPos(actor, lock_pos);
        }
    }
}

#ifdef __cplusplus
}
#endif

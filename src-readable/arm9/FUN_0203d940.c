// FUN_0203d940 - readable. matched: src/arm9/FUN_0203d940.c
/* Trigger combo-B attack if the player is in state 10 and unblocked, bind hitboxes, and auto-face the locked target. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Player_TriggerComboB(G9PlayerComboActorU32 *actor, u32 yaw, u32 action_arg)
{
    u32 lock_pos[3];
    actor->facing_yaw = G9_AS_U16(yaw);
    if (actor->action_state == G9_ACTION_STATE_COMBO_B && !G9Player_IsActionBlocked(actor)) {
        G9FieldUnit_BeginComboB(actor, yaw, action_arg);
        G9Player_BindComboBHitboxes(actor);
        if (!actor->IsAutoAimDisabled()) {
            if (actor->QueryLockTargetPos(lock_pos, action_arg) == 1)
                G9FieldUnit_FaceTargetPos(actor, lock_pos);
        }
    }
}

#ifdef __cplusplus
}
#endif

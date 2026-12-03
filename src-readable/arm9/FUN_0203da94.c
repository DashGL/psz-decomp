// FUN_0203da94 - readable. matched: src/arm9/FUN_0203da94.c
/* Trigger player evade/dodge roll when unblocked, start animation 21 with chain blend flag, and face locked target. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Player_TriggerEvade(G9PlayerComboActorPtr *actor, u32 yaw, void *action_ctx)
{
    u32 lock_pos[3];
    actor->facing_yaw = G9_AS_U16(yaw);
    if (actor->action_state == G9_ACTION_STATE_COMBO_A || G9Player_IsActionBlocked(actor))
        return;
    G9FieldUnit_BeginEvade(actor, yaw, action_ctx);
    if (G9_ENUM_BOOL(actor->action_flags & G9_ACTION_FLAG_CHAIN_BLEND))
        G9Player_PlayActionAnim(actor, G9_EVADE_ANIM_ID, actor->chain_param, G9_BLEND_CHAIN);
    else
        G9Player_PlayActionAnim(actor, G9_EVADE_ANIM_ID, actor->chain_param, G9_BLEND_NONE);
    actor->combo_pending = 0;
    if (!actor->IsAutoAimDisabled() && actor->QueryLockTargetPos(lock_pos, action_ctx) == 1)
        G9FieldUnit_FaceTargetPos(actor, lock_pos);
}

#ifdef __cplusplus
}
#endif

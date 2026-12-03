// FUN_0206eb28 - readable. matched: src/arm9/FUN_0206eb28.c
/* Transition a field unit into attack state 9, starting animation 14 and optional chain effect 123, and bind tick hook. */
#include "psz_game_v8.h"

void FieldUnit_BeginAttackState(G8AttackAnimActor *actor, u32 yaw, u32 flag)
{
    actor->facing_yaw = yaw;
    if (actor->sub_state == 8 || actor->sub_state == 11) {
        if (actor->actor_state != 5 && actor->actor_state != 6) {
            if (G8_ENUM_BOOL(actor->action_flags & G8_COMBO_FLAG_WINDOW_CLEAR)) {
                G8Actor_PlayAnim(actor, 14, actor->chain_param, 9);
                G8Actor_SpawnActionFx(actor, 123, 0);
            } else
                G8Actor_PlayAnim(actor, 14, actor->chain_param, 0);
            actor->actor_state = 9;
        } else {
            if (G8_ENUM_BOOL(actor->action_flags & G8_COMBO_FLAG_WINDOW_CLEAR)) {
                G8Actor_PlayAnim(actor, 14, actor->chain_param, 9);
                G8Actor_SpawnActionFx(actor, 123, 0);
            }
            actor->actor_state = 9;
        }
    } else {
        if (G8_ENUM_BOOL(actor->action_flags & G8_COMBO_FLAG_WINDOW_CLEAR)) {
            G8Actor_PlayAnim(actor, 14, actor->chain_param, 9);
            G8Actor_SpawnActionFx(actor, 123, 0);
        } else
            G8Actor_PlayAnim(actor, 14, actor->chain_param, 0);
        actor->actor_state = 9;
    }
    G8Unit_SetSubState(actor, 0);
    actor->attack_flag = G8_AS_U8(flag);
    G8Actor_SetStateCallback(actor, G8Actor_OnAttackTick);
}

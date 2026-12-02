// FUN_0206f090 - readable. matched: src/arm9/FUN_0206f090.c
// Halts movement speed, applies facing yaw, and transitions a non-idle unlocked player into idle anim 0.

#include <psz_player.h>

void PlayerActor_EnterIdleState(PlayerActor *actor, u32 yaw) {
    actor->move_speed = 0;
    actor->yaw = yaw;
    if (actor->state && !PlayerActor_IsInAnimLoadState(actor)) {
        PlayerActor_TrySetAnimLoop(actor, 0);
        if (PlayerActor_TryPlayBankAnim(actor, 0, actor->anim_speed, 4))
            actor->state = PLAYER_STATE_IDLE;
    }
}

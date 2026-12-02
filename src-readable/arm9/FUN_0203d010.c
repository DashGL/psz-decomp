// FUN_0203d010 - readable. matched: src/arm9/FUN_0203d010.c
// Forces the local player back into idle when in a cancellable movement or action state (1..8 except 4).

#include <psz_player.h>

void LocalPlayer_ResetIdleIfActive(PlayerActor *actor) {
    u32 cur_state = actor->state;
    if (cur_state < 9 && cur_state != PLAYER_STATE_IDLE && cur_state != 4)
        PlayerActor_StopAndIdle(actor);
}

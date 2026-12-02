// FUN_020391cc - readable. matched: src/arm9/FUN_020391cc.c
// Updates animation loop mode unless motion loading is active, in which case flags pending idle reset.

#include <psz_player.h>

int PlayerActor_TrySetAnimLoop(PlayerActor *actor, void *loop_arg) {
    if (!PlayerActor_IsInAnimLoadState(actor))
        return PlayerBase_SetAnimLoop(actor, loop_arg);
    actor->actor_flags |= PLAYER_FLAG_PENDING_IDLE;
    return 0;
}

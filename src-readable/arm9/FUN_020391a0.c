// FUN_020391a0 - readable. matched: src/arm9/FUN_020391a0.c
// Updates animation playback speed unless motion loading is active, in which case flags pending idle reset.

#include <psz_player.h>

int PlayerActor_TrySetAnimSpeed(PlayerActor *actor, void *speed_arg) {
    if (!PlayerActor_IsInAnimLoadState(actor))
        return PlayerBase_SetAnimSpeed(actor, speed_arg);
    actor->actor_flags |= PLAYER_FLAG_PENDING_IDLE;
    return 0;
}

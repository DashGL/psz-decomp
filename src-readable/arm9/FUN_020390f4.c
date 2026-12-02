// FUN_020390f4 - readable. matched: src/arm9/FUN_020390f4.c
// Returns 1 if the player actor is in a motion-bank transition state (23, 24, or 25).

#include <psz_player.h>

int PlayerActor_IsInAnimLoadState(PlayerActor *actor) {
    if (actor->state - PLAYER_STATE_ANIM_WAIT <= 2u)
        return 1;
    return 0;
}

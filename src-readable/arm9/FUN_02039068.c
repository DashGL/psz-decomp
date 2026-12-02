// FUN_02039068 - readable. matched: src/arm9/FUN_02039068.c
/* Set or clear the freeze/movement/input lock bits on a PlayerActor. */
#include <psz_player.h>

void PlayerActor_SetInputFrozen(PlayerActor *actor, int frozen)
{
    if (frozen) {
        actor->actor_flags |= PLAYER_FLAG_FREEZE_INPUT;
        actor->actor_flags |= PLAYER_FLAG_LOCK_MOVE;
        actor->actor_flags |= PLAYER_FLAG_LOCK_INPUT;
    } else {
        actor->actor_flags &= ~PLAYER_FLAG_FREEZE_INPUT;
        actor->actor_flags &= ~PLAYER_FLAG_LOCK_MOVE;
        actor->actor_flags &= ~PLAYER_FLAG_LOCK_INPUT;
    }
}

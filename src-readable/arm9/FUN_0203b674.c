// FUN_0203b674 - readable. matched: src/arm9/FUN_0203b674.c
/* Return 1 when the PlayerActor does not yet have the Jellen status flag set. */
#include <psz_player.h>

#ifdef __cplusplus
extern "C" {
#endif

int PlayerActor_CanReceiveJellen(const PlayerActor *actor)
{
    int clear = PlayerActor_TestFlagClearBool(actor, PLAYER_FLAG_STATUS_JELLEN);

    if (clear)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif

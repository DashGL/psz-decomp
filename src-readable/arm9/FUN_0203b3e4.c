// FUN_0203b3e4 - readable. matched: src/arm9/FUN_0203b3e4.c
/* Return 1 when the PlayerActor is in the technique-casting state (19). */
#include <psz_player.h>

int PlayerActor_IsCastingTech(const PlayerActor *actor)
{
    if (actor->state == PLAYER_STATE_TECH_CAST)
        return 1;
    return 0;
}

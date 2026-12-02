// FUN_0203aecc - readable. matched: src/arm9/FUN_0203aecc.c
/* Return 1 while the PlayerActor is in an active gameplay state (< EQUIP_REFRESH). */
#include <psz_player.h>

int PlayerActor_IsInActiveState(const PlayerActor *actor)
{
    return actor->state < PLAYER_STATE_EQUIP_REFRESH;
}

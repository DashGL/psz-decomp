// FUN_0203bca0 - readable. matched: src/arm9/FUN_0203bca0.c
/* Reset a PlayerActor's Photon Blast gauge to zero and return the actor. */
#include <psz_player.h>

PlayerActor *PlayerActor_ClearPBGauge(PlayerActor *actor)
{
    actor->pb_gauge = 0;
    return actor;
}

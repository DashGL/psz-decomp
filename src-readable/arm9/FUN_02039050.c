// FUN_02039050 - readable. matched: src/arm9/FUN_02039050.c
/* Assign the attack callback handle on a PlayerActor and return the actor. */
#include <psz_player.h>

PlayerActor *PlayerActor_SetAttackCallback(PlayerActor *actor, u32 callback_id)
{
    actor->attack_callback = callback_id;
    return actor;
}

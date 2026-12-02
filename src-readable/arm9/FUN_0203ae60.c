// FUN_0203ae60 - readable. matched: src/arm9/FUN_0203ae60.c
/* Return 1 when the PlayerActor has 0 HP (dead / incapacitated). */
#include <psz_player.h>

int PlayerActor_IsDead(const PlayerActor *actor)
{
    return actor->hp == 0;
}

// FUN_02037ff0 - readable. matched: src/arm9/FUN_02037ff0.c
/* Teleport a PlayerActor to a VecFx32 position by forwarding its x, y, z components. */
#include <psz_player.h>

void PlayerBase_TeleportVec(PlayerActor *actor, const VecFx32 *dest)
{
    PlayerBase_TeleportPos(actor, dest->x, dest->y, dest->z);
}

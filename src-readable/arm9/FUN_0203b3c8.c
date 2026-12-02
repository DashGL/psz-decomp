// FUN_0203b3c8 - readable. matched: src/arm9/FUN_0203b3c8.c
/* Return 1 when the PlayerActor has the invincibility actor flag set. */
#include <psz_player.h>

int PlayerActor_IsInvincible(const PlayerActor *actor)
{
    u32 invuln = PlayerActor_TestFlagBool(actor, PLAYER_FLAG_INVINCIBLE);

    if (invuln)
        return 1;
    return 0;
}

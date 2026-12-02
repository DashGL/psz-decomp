// FUN_0203b41c - readable. matched: src/arm9/FUN_0203b41c.c
/* Return 1 when the PlayerActor is either in a damage state or casting a technique. */
#include <psz_player.h>

int PlayerActor_IsBusyCombatState(PlayerActor *actor)
{
    if (PlayerActor_IsInDamageState(actor) || PlayerActor_IsCastingTech(actor))
        return 1;
    return 0;
}

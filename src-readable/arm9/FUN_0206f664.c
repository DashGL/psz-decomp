// FUN_0206f664 - readable. matched: src/arm9/FUN_0206f664.c
/* Forward a non-null player actor to PlayerAction_SpawnHitEffectB. */
#include <psz_field_ai.h>

void PlayerAction_TrySpawnHitFxB(FieldPlayerActor *actor)
{
    if (actor)
        PlayerAction_SpawnHitEffectB(actor);
}

// FUN_0206f5e4 - readable. matched: src/arm9/FUN_0206f5e4.c
/* Forward a non-null player actor to PlayerAction_SpawnHitEffectA. */
#include <psz_field_ai.h>

void PlayerAction_TrySpawnHitFxA(FieldPlayerActor *actor)
{
    if (actor)
        PlayerAction_SpawnHitEffectA(actor);
}

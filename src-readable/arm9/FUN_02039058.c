// FUN_02039058 - readable. matched: src/arm9/FUN_02039058.c
/* Destroy an optional PlayerActor via deleting-destructor vtable slot 1. */
#include <psz_player.h>

void PlayerActor_DestroyOptional(PlayerActor *actor)
{
    if (actor)
        if (actor)
            actor->vtable->destroy(actor);
}

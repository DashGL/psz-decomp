// FUN_0203c824 - readable. matched: src/arm9/FUN_0203c824.c
/* Destroy an optional LocalPlayer via deleting-destructor vtable slot 1. */
#include <psz_player.h>

void LocalPlayer_DestroyOptional(PlayerActor *actor)
{
    if (actor)
        if (actor)
            actor->vtable->destroy(actor);
}

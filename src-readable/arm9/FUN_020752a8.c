// FUN_020752a8 - readable. matched: src/arm9/FUN_020752a8.c
/* Deleting destructor for a remote player actor using the secondary heap allocator. */
#include <psz_action_ui.h>

PlayerActionActor *RemotePlayerActor_Delete(PlayerActionActor *actor)
{
    PlayerActorBase_Dtor(actor);
    psz_free_secondary(actor);
    return actor;
}

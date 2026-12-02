// FUN_0207529c - readable. matched: src/arm9/FUN_0207529c.c
/* Non-deleting destructor for a remote player actor. */
#include <psz_action_ui.h>

PlayerActionActor *RemotePlayerActor_Dtor(PlayerActionActor *actor)
{
    PlayerActorBase_Dtor(actor);
    return actor;
}

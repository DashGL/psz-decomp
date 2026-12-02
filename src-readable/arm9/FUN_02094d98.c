// FUN_02094d98 - readable. matched: src/arm9/FUN_02094d98.c
/* Release player sub-objects, clear combat state, and set the action-lock flag bit. */
#include <psz_msg_ui.h>

void UiPlayer_ResetAndLock(UiPlayerActor *actor)
{
    UiPlayer_ReleaseSubObjects(actor);
    UiPlayer_ClearCombatState(actor);
    actor->actor_flags |= UI_ACTOR_ACTION_LOCK_BIT;
}

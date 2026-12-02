// FUN_02094d84 - readable. matched: src/arm9/FUN_02094d84.c
/* Clear the action-lock bit (bit 27) in a UiPlayerActor actor_flags word. */
#include <psz_msg_ui.h>

void UiPlayer_ClearActionLock(UiPlayerActor *actor)
{
    actor->actor_flags &= ~UI_ACTOR_ACTION_LOCK_BIT;
}

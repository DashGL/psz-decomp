// FUN_0207007c - readable. matched: src/arm9/FUN_0207007c.c
/* Clear the action-lock flag on a player actor and reset its pending slot byte. */
#include <psz_action_ui.h>

PlayerActionActor *PlayerAction_ClearLockFlag(PlayerActionActor *actor)
{
    actor->action_flags &= ~ACTION_LOCK_FLAG_BIT;
    actor->pending_slot = ACTION_PENDING_SLOT_NONE;
    return actor;
}

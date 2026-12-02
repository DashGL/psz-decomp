// FUN_020acc8c - readable. matched: src/arm9/FUN_020acc8c.c
/* Snapshot the actor's current yaw, compute a new target yaw for the given mode, and cache it. */
#include <psz_ui_v2.h>

void ActorFacing_UpdateTargetYaw(ActorCombatStats *actor, s32 facing_mode)
{
    actor->prev_yaw = actor->current_yaw;
    actor->target_yaw = ActorFacing_ComputeTargetYaw(actor, facing_mode);
    actor->cached_target_yaw = actor->target_yaw;
}

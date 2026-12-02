// FUN_02075124 - readable. matched: src/arm9/FUN_02075124.c
/* Assign a 3D sync target position vector onto a player actor. */
#include <psz_action_ui.h>

void PlayerActor_SetSyncTargetPos(PlayerActionActor *actor, const VecFx32 *target_pos)
{
    VecFx32_Assign(&actor->sync_target_pos, target_pos);
}

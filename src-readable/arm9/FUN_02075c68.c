// FUN_02075c68 - readable. matched: src/arm9/FUN_02075c68.c
/* Teleport a remote player actor to an XZ position, sync previous positions, and update party flags. */
#include <psz_action_ui.h>

void RemotePlayerActor_TeleportXZ(PlayerActionActor *actor, const Vec2Fx32 *xz_pos)
{
    VecFx32 target_vec;

    actor->teleport_dirty = 1;
    fx32 target_z = xz_pos->z;
    target_vec.x = xz_pos->x;
    target_vec.y = 0;
    target_vec.z = target_z;
    PlayerActor_TeleportVec(actor, &target_vec);
    VecFx32_Assign(&actor->prev_position, VecFx32_Assign(&actor->sync_position, &actor->position));
    actor->action_flags |= ACTION_SYNC_TELEPORT_BIT;
    if (PartyMgr_GetSlotByPlayerId(actor->player_id) == 1) {
        actor->action_flags &= ~ACTION_SYNC_FLAG_BIT1;
        actor->action_flags &= ~ACTION_SYNC_FLAG_BIT0;
    }
}

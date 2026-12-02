// FUN_0203e4a0 - readable. matched: src/arm9/FUN_0203e4a0.c
/* Teleport a player actor to a new world position and transmit a network position/yaw sync packet. */
#include <psz_stage_v4.h>

void PlayerActor_TeleportAndSync(PlayerActorV4 *actor, void *target_pos)
{
    PlayerActor_TeleportVecV4(actor, target_pos);
    NetSync_SendPlayerTurnV4(actor->net_sync_ctx, actor->actor_id, target_pos, actor->yaw);
}

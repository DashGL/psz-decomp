// FUN_020907a0 - readable. matched: src/arm9/FUN_020907a0.c
/* Clear local movement state and broadcast a network warp-position update for the player actor. */
#include <psz_ui_v4.h>

s32 NetPlayer_SendWarpPos(NetPlayerActor *actor)
{
    if (actor) {
        PlayerActor_ClearMoveState(actor, 0);
        NetSync_SendActorPos(g_NetActionQueueDat, actor->net_actor_id, &actor->pos, actor->facing_yaw, NET_MOVE_PKT_WARP);
        return 1;
    }
    return 0;
}

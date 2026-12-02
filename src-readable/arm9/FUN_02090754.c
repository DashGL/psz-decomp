// FUN_02090754 - readable. matched: src/arm9/FUN_02090754.c
/* Broadcast a network stop-position update for the given player actor. */
#include <psz_ui_v4.h>

s32 NetPlayer_SendStopPos(NetPlayerActor *actor)
{
    if (actor) {
        NetSync_SendActorPos(g_NetActionQueueDat, actor->net_actor_id, &actor->pos, actor->facing_yaw, NET_MOVE_PKT_STOP);
        return 1;
    }
    return 0;
}

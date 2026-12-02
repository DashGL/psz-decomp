// FUN_02090780 - readable. matched: src/arm9/FUN_02090780.c
/* Broadcast a raw network stop-position packet from explicit actor ID, position, and yaw values. */
#include <psz_ui_v4.h>

s32 NetPlayer_SendStopPosRaw(s32 actor_id, const VecFx32 *pos, u32 yaw)
{
    NetSync_SendActorPos(g_NetActionQueueDat, actor_id, pos, yaw, NET_MOVE_PKT_STOP);
    return 1;
}

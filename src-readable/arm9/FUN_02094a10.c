// FUN_02094a10 - readable. matched: src/arm9/FUN_02094a10.c
/* Broadcast a network stance-and-yaw update when the requested stance differs from current stance. */
#include <psz_ui_v4.h>

void NetPlayer_SendStanceYawIfChanged(NetPlayerActor *actor, s32 next_stance)
{
    if (actor && actor->action_stance != next_stance)
        NetSync_SendStanceYaw(g_NetPlayerSyncQueue, actor->net_actor_id, next_stance, actor->facing_yaw);
}

// FUN_020948c0 - readable. matched: src/arm9/FUN_020948c0.c
/* Broadcast a kind-1 positioned network action event for the player actor. */
#include <psz_ui_v4.h>

void NetPlayer_SendActionKindB(NetPlayerActor *actor, s32 action_val)
{
    if (actor)
        NetSync_SendPosAction(g_NetPlayerSyncQueue, actor->net_actor_id, &actor->pos, actor->net_seq_yaw, NET_PLAYER_ACTION_KIND_B, action_val);
}

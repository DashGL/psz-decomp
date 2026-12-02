// FUN_02094848 - readable. matched: src/arm9/FUN_02094848.c
/* Broadcast a network idle synchronization packet for the given player actor. */
#include <psz_ui_v4.h>

void NetPlayer_SendIdleSync(NetPlayerActor *actor)
{
    if (actor)
        NetSync_SendIdle(g_NetPlayerSyncQueue, actor->net_actor_id, 0);
}

// FUN_020947a0 - readable. matched: src/arm9/FUN_020947a0.c
/* Enter walk state on the sync interval, broadcast a walk position packet, and reset the sync tick. */
#include <psz_ui_v4.h>

void NetPlayer_SyncWalkPos(NetPlayerActor *actor)
{
    if (actor && actor->state_sync_tick % NET_PLAYER_SYNC_INTERVAL == 0) {
        if (actor->actor_state != NET_PLAYER_STATE_WALK)
            PlayerActor_EnterWalkState(actor);
        NetSync_SendActorPos(g_NetPlayerSyncQueue, actor->net_actor_id, &actor->pos, actor->facing_yaw, NET_MOVE_PKT_WALK);
        actor->state_sync_tick = 0;
    }
}

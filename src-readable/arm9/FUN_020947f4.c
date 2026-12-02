// FUN_020947f4 - readable. matched: src/arm9/FUN_020947f4.c
/* Enter run state on the sync interval, broadcast a run position packet, and reset the sync tick. */
#include <psz_ui_v4.h>

void NetPlayer_SyncRunPos(NetPlayerActor *actor)
{
    if (actor && actor->actor_state != NET_PLAYER_STATE_RUN && actor->state_sync_tick % NET_PLAYER_SYNC_INTERVAL == 0) {
        PlayerActor_EnterRunState(actor);
        NetSync_SendActorPos(g_NetPlayerSyncQueue, actor->net_actor_id, &actor->pos, actor->facing_yaw, NET_MOVE_PKT_RUN);
        actor->state_sync_tick = 0;
    }
}

// FUN_020945e0 - readable. matched: src/arm9/FUN_020945e0.c
/* Periodically send a network movement-mode packet every 10 ticks and apply the actor's move mode. */
#include <psz_ui_v4.h>

void NetPlayer_SyncMoveAction(NetPlayerActor *actor, s32 move_mode)
{
    if (actor) {
        if (actor->move_sync_tick % NET_PLAYER_SYNC_INTERVAL == 0)
            NetSync_SendMoveMode(g_NetPlayerSyncQueue, actor->net_actor_id, &actor->pos, move_mode, actor->net_seq_yaw, actor->move_speed);
        PlayerActor_SetMoveMode(actor, move_mode, actor->action_param);
    }
}

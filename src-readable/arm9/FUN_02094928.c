// FUN_02094928 - readable. matched: src/arm9/FUN_02094928.c
/* Reset the actor's sync cooldown and broadcast a kind-2 positioned network action event. */
#include <psz_ui_v4.h>

void NetPlayer_SendActionKindC(NetPlayerActor *actor, s32 action_val)
{
    if (actor) {
        actor->sync_cooldown = NET_PLAYER_SYNC_COOLDOWN_RESET;
        NetSync_SendPosAction(g_NetPlayerSyncQueue, actor->net_actor_id, &actor->pos, actor->net_seq_yaw, NET_PLAYER_ACTION_KIND_C, action_val);
    }
}

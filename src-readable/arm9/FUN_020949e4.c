// FUN_020949e4 - readable. matched: src/arm9/FUN_020949e4.c
/* Reset the actor's sync cooldown and broadcast a valid stance change event. */
#include <psz_ui_v4.h>

void NetPlayer_SendStanceEvent(NetPlayerActor *actor, s32 stance_val)
{
    if (actor && stance_val != NET_PLAYER_ACTION_NONE) {
        actor->sync_cooldown = NET_PLAYER_SYNC_COOLDOWN_RESET;
        NetSync_SendStanceEvent(g_NetPlayerSyncQueue, actor->net_actor_id, stance_val);
    }
}

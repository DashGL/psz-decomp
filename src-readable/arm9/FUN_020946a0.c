// FUN_020946a0 - readable. matched: src/arm9/FUN_020946a0.c
// Transitions a player into idle, broadcasts network position/yaw sync, and clears idle timer and lock bits.

#include <psz_player.h>

extern char g_NetPlayerSyncBuf[];

void PlayerActor_StopAndIdle(PlayerActor *actor) {
    if (!actor)
        return;
    if (actor->state == PLAYER_STATE_EMOTE) {
        PlayerActor_EnterIdleState(actor, actor->yaw);
        NetSync_SendPlayerState(g_NetPlayerSyncBuf, actor->player_id, &actor->pos, actor->yaw, 2);
        actor->idle_timer = 0;
        actor->actor_flags &= ~PLAYER_FLAG_ACTION_LOCK;
    } else if (actor->state == PLAYER_STATE_IDLE) {
        if (PlayerActor_TestFlagBool(actor, PLAYER_FLAG_PENDING_IDLE)) {
            PlayerActor_EnterIdleState(actor, actor->yaw);
            NetSync_SendPlayerState(g_NetPlayerSyncBuf, actor->player_id, &actor->pos, actor->yaw, 0);
            actor->idle_timer = 0;
            actor->actor_flags &= ~PLAYER_FLAG_ACTION_LOCK;
            actor->actor_flags &= ~PLAYER_FLAG_PENDING_IDLE;
        }
    } else {
        PlayerActor_EnterIdleState(actor, actor->yaw);
        NetSync_SendPlayerState(g_NetPlayerSyncBuf, actor->player_id, &actor->pos, actor->yaw, 0);
        actor->idle_timer = 0;
        actor->actor_flags &= ~PLAYER_FLAG_ACTION_LOCK;
    }
}

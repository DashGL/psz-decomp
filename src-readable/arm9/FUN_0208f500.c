// FUN_0208f500 - readable. matched: src/arm9/FUN_0208f500.c
/* Set the actor's hit-sync lock flag, start hit stun outside attack states, and run the hit callback. */
#include <psz_ui_v4.h>

void NetPlayer_ApplyHitSyncLock(NetPlayerActor *actor, s32 hit_arg_a, s32 hit_arg_b, s32 hit_arg_c)
{
    if (actor) {
        actor->status_flags |= NET_ACTOR_FLAG_SYNC_LOCK;
        if (actor->actor_state != NET_ACTOR_STATE_ATTACK_A && actor->actor_state != NET_ACTOR_STATE_ATTACK_B)
            PlayerActor_BeginHitStun(actor, actor->facing_yaw);
    }
    NetPlayer_ApplyHitCallback(actor, hit_arg_a, hit_arg_b, hit_arg_c);
}

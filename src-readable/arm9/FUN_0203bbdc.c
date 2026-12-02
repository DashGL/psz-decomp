// FUN_0203bbdc - readable. matched: src/arm9/FUN_0203bbdc.c
/* Store pending HP/PP heal amounts on a PlayerActor and broadcast heal-sync event 38. */
#include <psz_player.h>

void PlayerActor_QueueHealSync(PlayerActor *actor, u32 heal_hp, u32 heal_pp)
{
    u32 pid;

    actor->pending_heal_hp = heal_hp;
    actor->pending_heal_pp = heal_pp;
    pid = actor->player_id;
    PlayerEvent_Send(pid, PLAYER_EVENT_HEAL_SYNC, pid, 0, 0);
}

// FUN_0203bbfc - readable. matched: src/arm9/FUN_0203bbfc.c
/* Restore a PlayerActor's HP/PP to max, zero PB gauge, and clear status timers. */
#include <psz_player.h>

void PlayerActor_RestoreFullStats(PlayerActor *actor)
{
    actor->hp = actor->appearance.max_hp;
    actor->pp = actor->appearance.max_pp;
    actor->pb_gauge = 0;
    StatusTimers_Reset(actor->status_timers);
}

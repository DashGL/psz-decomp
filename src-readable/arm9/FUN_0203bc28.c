// FUN_0203bc28 - readable. matched: src/arm9/FUN_0203bc28.c
/* Restore HP/PP on area change: revive to 1 HP during an active quest, else full heal. */
#include <psz_player.h>

extern s32 g_QuestSessionState[];

void PlayerActor_RestoreAreaStats(PlayerActor *actor)
{
    if (QuestSession_IsActive(g_QuestSessionState)) {
        if (!actor->hp) {
            actor->hp = 1;
            actor->pb_gauge = 0;
        }
    } else {
        actor->hp = actor->appearance.max_hp;
        actor->pp = actor->appearance.max_pp;
        actor->pb_gauge = 0;
    }
    StatusTimers_Reset(actor->status_timers);
}

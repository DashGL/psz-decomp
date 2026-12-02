// FUN_0203b874 - readable. matched: src/arm9/FUN_0203b874.c
/* Sum the status-level bytes across all occupied status slots on a PlayerActor. */
#include <psz_player.h>

int PlayerActor_SumStatusLevels(const PlayerActor *actor)
{
    int level_sum = 0;
    int slot;

    for (slot = 0; slot < PLAYER_STATUS_SLOT_COUNT; slot++)
        if (actor->status_ids[slot] != PLAYER_STATUS_EMPTY)
            level_sum += actor->status_levels[slot];
    return level_sum;
}

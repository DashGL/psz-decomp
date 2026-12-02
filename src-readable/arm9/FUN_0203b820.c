// FUN_0203b820 - readable. matched: src/arm9/FUN_0203b820.c
/* Count how many of the 4 status slots on a PlayerActor are currently occupied. */
#include <psz_player.h>

int PlayerActor_CountActiveStatuses(const PlayerActor *actor)
{
    int active_count = 0;
    int slot;

    for (slot = 0; slot < PLAYER_STATUS_SLOT_COUNT; slot++)
        if (actor->status_ids[slot] != PLAYER_STATUS_EMPTY)
            active_count++;
    return active_count;
}

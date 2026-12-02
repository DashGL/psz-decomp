// FUN_02039038 - readable. matched: src/arm9/FUN_02039038.c
/* Record an entry in the PlayerActor's 8-slot hit-history table and clear dirty flag. */
#include <psz_player.h>

void PlayerActor_SetHitHistory(PlayerActor *actor, u32 slot, u32 entry_val)
{
    if (slot < PLAYER_HIT_HISTORY_LEN) {
        actor->hit_history[slot] = entry_val;
        actor->hit_history_dirty = 0;
    }
}

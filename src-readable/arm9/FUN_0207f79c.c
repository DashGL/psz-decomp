// FUN_0207f79c - readable. matched: src/arm9/FUN_0207f79c.c
/* Return the signed buff/debuff level stored in buff slot slot_idx. */
#include <psz_status.h>

s32 StatusTimers_GetBuffLevel(StatusTimers *timers, int slot_idx)
{
    return timers->buffs[slot_idx].level;
}

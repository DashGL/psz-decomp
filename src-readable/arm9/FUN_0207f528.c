// FUN_0207f528 - readable. matched: src/arm9/FUN_0207f528.c
/* Clear a single StatusBuff slot when slot_idx is in [0, 2). */
#include <psz_status.h>

void StatusTimers_ClearBuff(StatusTimers *timers, int slot_idx)
{
    if (slot_idx >= 0 && slot_idx < STATUS_BUFF_SLOTS)
        StatusBuff_Reset(&timers->buffs[slot_idx]);
}

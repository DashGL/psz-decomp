// FUN_0207f4fc - readable. matched: src/arm9/FUN_0207f4fc.c
/* Reset the active ailment and both buff slots of a StatusTimers instance. */
#include <psz_status.h>

void StatusTimers_Reset(StatusTimers *timers)
{
    int slot_idx;

    StatusAilment_Reset(&timers->ailment);
    for (slot_idx = 0; slot_idx < STATUS_BUFF_SLOTS; slot_idx++)
        StatusBuff_Reset(&timers->buffs[slot_idx]);
}

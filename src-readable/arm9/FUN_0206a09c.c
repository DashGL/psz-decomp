// FUN_0206a09c - readable. matched: src/arm9/FUN_0206a09c.c
/* Clear all 8 sound alarm callback slots and reset their generation counters. */
#include <psz_nns_g3d.h>

void SND_AlarmInit(void)
{
    s32 slot_idx;
    SndAlarmSlot *slot_ptr = g_SndAlarmTable;

    for (slot_idx = 0; slot_idx < SND_ALARM_COUNT; slot_idx++, slot_ptr++) {
        slot_ptr->callback = 0;
        slot_ptr->arg = 0;
        slot_ptr->generation = 0;
    }
}

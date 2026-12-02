// FUN_0207f934 - readable. matched: src/arm9/FUN_0207f934.c
/* Pack active ailment and buff timers from StatusTimers into a StatusSyncState. */
#include <psz_status.h>

void StatusTimers_ExportState(StatusTimers *timers, StatusSyncState *out_state)
{
    int slot_idx;
    StatusBuff *src_buffs;
    StatusBuffSync *dst_buffs;

    out_state->ailment_type = timers->ailment.type;
    out_state->ailment_level = timers->ailment.level;
    out_state->ailment_duration = timers->ailment.duration;
    src_buffs = timers->buffs;
    dst_buffs = out_state->buffs;
    for (slot_idx = 0; slot_idx < STATUS_BUFF_SLOTS; slot_idx++) {
        dst_buffs[slot_idx].level = src_buffs[slot_idx].level;
        dst_buffs[slot_idx].duration = src_buffs[slot_idx].duration;
    }
}

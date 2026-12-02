// FUN_0207f960 - readable. matched: src/arm9/FUN_0207f960.c
/* Unpack validated ailment and buff timers from a StatusSyncState into StatusTimers. */
#include <psz_status.h>

void StatusTimers_ImportState(StatusTimers *timers, const StatusSyncState *in_state)
{
    int ail_type = in_state->ailment_type;
    int ail_lvl = in_state->ailment_level;
    int slot_idx;

    if (ail_type >= 0 && ail_type < STATUS_AILMENT_COUNT &&
        ail_lvl > 0 && ail_lvl <= STATUS_LEVEL_MAX) {
        StatusAilment_Reset(&timers->ailment);
        timers->ailment.type = ail_type;
        timers->ailment.level = in_state->ailment_level;
        timers->ailment.duration = in_state->ailment_duration;
        timers->ailment.tick_timer = StatusTimers_GetTickInterval(
            timers, timers->ailment.type, timers->ailment.level);
    }
    for (slot_idx = 0; slot_idx < STATUS_BUFF_SLOTS; slot_idx++) {
        StatusBuff *dst_buff = &timers->buffs[slot_idx];
        const StatusBuffSync *src_buff = &in_state->buffs[slot_idx];
        int buff_lvl = src_buff->level;

        if ((buff_lvl > 0 && buff_lvl <= STATUS_LEVEL_MAX) ||
            (buff_lvl < 0 && buff_lvl >= -STATUS_LEVEL_MAX)) {
            dst_buff->duration = 0;
            dst_buff->level = buff_lvl;
            dst_buff->duration = src_buff->duration;
        }
    }
}

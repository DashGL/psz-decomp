// FUN_02069678 - readable. matched: src/arm9/FUN_02069678.c
/* Cancel generation tokens for targeted alarms and enqueue a stop-timer sound command. */
#include <psz_nns_g3d.h>

void SND_StopTimer(u32 ch_bitmask, u32 cap_bitmask, u32 alarm_bitmask, u32 flags)
{
    s32 alarm_idx;
    u32 pending_mask = alarm_bitmask;

    for (alarm_idx = 0; alarm_idx < SND_ALARM_COUNT && pending_mask; alarm_idx++, pending_mask >>= 1) {
        if (pending_mask & 1)
            SND_AlarmCancel(alarm_idx);
    }
    SND_PushCommand(SND_CMD_STOP_TIMER, ch_bitmask, cap_bitmask, alarm_bitmask, flags);
}

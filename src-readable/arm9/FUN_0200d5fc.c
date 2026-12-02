// FUN_0200d5fc - readable. matched: src/arm9/FUN_0200d5fc.c
/* Allocate the lowest unused hardware sound alarm slot (0..7), or return invalid if full. */
#include <psz_sdk_arm.h>

u32 NNS_SndAllocAlarm(void)
{
    u32 used_mask = g_NnsSndResMgr.alarm_mask;
    s32 alarm_idx;
    u32 slot_bit = 1;

    for (alarm_idx = 0; alarm_idx < NNS_SND_ALARM_COUNT; ++alarm_idx, slot_bit <<= 1) {
        if (!(used_mask & slot_bit)) {
            g_NnsSndResMgr.alarm_mask |= slot_bit;
            return alarm_idx;
        }
    }
    return NNS_SND_ALARM_INVALID;
}

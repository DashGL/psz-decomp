// FUN_0200d644 - readable. matched: src/arm9/FUN_0200d644.c
/* Return a previously allocated hardware sound alarm slot back to the free bitmask. */
#include <psz_sdk_arm.h>

void NNS_SndFreeAlarm(s32 alarm_no)
{
    g_NnsSndResMgr.alarm_mask &= ~SDK_ARM_BIT_MASK_S(alarm_no);
}

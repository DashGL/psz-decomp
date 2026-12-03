// FUN_02068b3c - readable. matched: src/arm9/FUN_02068b3c.c
/* Synchronously read the current calendar date from the Real-Time Clock. */
#include <psz_nitro_arm_v2.h>

s32 RTC_GetDate(RTCDate *date)
{
    s32 status = RTC_GetDateAsync(date, RTCi_SyncCallback, 0);

    g_RTCWorkRef.sync_result = status;
    if (!status)
        RTCi_WaitBusy(status);

    return g_RTCWorkRef.sync_result;
}

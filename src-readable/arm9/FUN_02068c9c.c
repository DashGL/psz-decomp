// FUN_02068c9c - readable. matched: src/arm9/FUN_02068c9c.c
/* Synchronously read both date and time from the Real-Time Clock in one transaction. */
#include <psz_nitro_arm_v2.h>

s32 RTC_GetDateTime(RTCDate *date, RTCTime *time)
{
    s32 status = RTC_GetDateTimeAsync(date, time, RTCi_SyncCallback, 0);

    g_RTCWorkRef.sync_result = status;
    if (!status)
        RTCi_WaitBusy(status);

    return g_RTCWorkRef.sync_result;
}

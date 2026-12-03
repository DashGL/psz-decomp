// FUN_02068be8 - readable. matched: src/arm9/FUN_02068be8.c
/* Synchronously read the current time of day from the Real-Time Clock. */
#include <psz_nitro_arm_v2.h>

s32 RTC_GetTime(RTCTime *time)
{
    s32 status = RTC_GetTimeAsync(time, RTCi_SyncCallback, 0);

    g_RTCWorkRef.sync_result = status;
    if (!status)
        RTCi_WaitBusy(status);

    return g_RTCWorkRef.sync_result;
}

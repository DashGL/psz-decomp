// FUN_020693d0 - readable. matched: src/arm9/FUN_020693d0.c
/* Convert an RTCDate and RTCTime pair into total seconds elapsed since 2000-01-01 00:00:00. */
#include <psz_nitro_arm_v2.h>

s64 RTC_ConvertDateTimeToSecond(const RTCDate *date, const RTCTime *time)
{
    s32 days = RTC_ConvertDateToDay(date);
    s32 day_secs;

    if (days == -1)
        return -1LL;

    day_secs = RTC_ConvertTimeToSecond(time);
    if (day_secs == -1)
        return -1LL;

    return NITRO_S64(days) * RTC_SECONDS_PER_DAY + day_secs;
}

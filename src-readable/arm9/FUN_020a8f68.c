// FUN_020a8f68 - readable. matched: src/arm9/FUN_020a8f68.c
/* Read the Nintendo DS RTC time and date and return elapsed seconds within the current month. */
#include <psz_hud_sys.h>

u32 RtcClock_GetMonthSeconds(void)
{
    RtcTimeBuf rtc_time;
    RtcDateBuf rtc_date;
    u32 total_sec = 0;

    if (!RTC_GetTime(&rtc_time))
        total_sec += rtc_time.second + (MAG_FEED_SECS_PER_MIN * rtc_time.minute + MAG_FEED_SECS_PER_HOUR * rtc_time.hour);
    if (!RTC_GetDate(&rtc_date))
        total_sec += MAG_FEED_SECS_PER_DAY * rtc_date.day;
    return total_sec;
}

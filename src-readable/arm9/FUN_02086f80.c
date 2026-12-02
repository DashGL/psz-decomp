// FUN_02086f80 - readable. matched: src/arm9/FUN_02086f80.c
/* Pack the current RTC year, month, day, hour, and minute into a SaveTimestamp. */
#include <psz_save.h>

void SaveProfile_StampRtcTime(SaveTimestamp *stamp)
{
    RtcDate rtc_date;
    RtcTime rtc_time;

    if (!RTC_GetDateTime(&rtc_date, &rtc_time)) {
        stamp->year = rtc_date.year;
        stamp->month = rtc_date.month;
        stamp->day = rtc_date.day;
        stamp->hour = rtc_time.hour;
        stamp->minute = rtc_time.minute;
    }
}

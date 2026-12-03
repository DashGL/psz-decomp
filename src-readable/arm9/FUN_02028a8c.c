// FUN_02028a8c - readable. matched: src/arm9/FUN_02028a8c.c
/* Read the DS RTC date and time and convert them into Unix epoch seconds. */
#include "psz_nns_arm_v3.h"

s32 CPSi_SslGetUnixTime(void)
{
    s32 rtc_date[4];
    s32 rtc_time[3];

    RTC_GetDate(rtc_date);
    RTC_GetTime(rtc_time);
    return RTC_ConvertDateTimeToSecond(rtc_date, rtc_time) + CPS_SSL_UNIX_EPOCH_2000_OFFSET;
}

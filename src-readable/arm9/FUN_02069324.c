// FUN_02069324 - readable. matched: src/arm9/FUN_02069324.c
/* Convert a validated RTCDate (year 0..99, month 1..12, day 1..31, week 0..6) to days since 2000. */
#include "psz_nitro_arm_v3.h"

u32 RTC_ConvertDateToDay(const RTCDate *date_in)
{
    u32 yr = date_in->year;
    u32 mon;
    u32 dom;
    u32 day_of_year;

    if (yr >= RTC_YEAR_MAX
        || (mon = date_in->month) < RTC_MONTH_MIN || mon > RTC_MONTH_MAX
        || (dom = date_in->day) < RTC_DAY_MIN || dom > RTC_DAY_MAX
        || date_in->week >= RTC_WEEK_MAX
        || mon < RTC_MONTH_MIN || mon > RTC_MONTH_MAX)
        return RTC_INVALID_DAY;

    day_of_year = (dom - 1) + g_RtcMonthStartDays[mon];
    if (mon >= 3 && !(yr & 3))
        day_of_year++;
    return yr * 365 + day_of_year + ((yr + 3) >> 2);
}

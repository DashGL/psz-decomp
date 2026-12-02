// FUN_02084b34 - readable. matched: src/arm9/FUN_02084b34.c
/* Compute and cache the packed RTC 10-minute timestamp when rtc_stamp is unset. */
#include <psz_save.h>

extern GameConfigGlobals g_GameConfigGlobals;

void GameConfig_UpdateRtcStamp(void)
{
    RtcDate rtc_date;
    RtcTime rtc_time;

    if (!g_GameConfigGlobals.rtc_stamp) {
        if (RTC_GetDateTime(&rtc_date, &rtc_time))
            g_GameConfigGlobals.rtc_stamp = 0;
        else
            g_GameConfigGlobals.rtc_stamp =
                (((rtc_date.year << 20) | (rtc_date.month << 16) | (rtc_date.day << 11)) |
                 (rtc_time.hour << 6) | rtc_time.minute) / 10;
    }
}

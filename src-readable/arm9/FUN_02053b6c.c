// FUN_02053b6c - readable. matched: src/arm9/FUN_02053b6c.c
/* Seed the temporary game ID counter from the RTC on first call and return the next 16-bit TGID. */
#include "psz_nitro_arm_v3.h"

u16 WM_GetNextTgid(void)
{
    RTCTime rtc_time;
    if (g_WmTgidCounter == WM_TGID_UNINIT) {
        RTC_Init();
        if (!RTC_GetTime(&rtc_time))
            g_WmTgidCounter = N3_U16(rtc_time.second + (rtc_time.minute << 8));
    }
    g_WmTgidCounter = N3_U16(g_WmTgidCounter + 1);
    return g_WmTgidCounter;
}

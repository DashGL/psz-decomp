// FUN_020c0c58 - readable. matched: src/arm9/FUN_020c0c58.c
/* Refresh the global cached RTC date from the hardware real-time clock. */
#include <psz_engine_v3.h>

u32 FriendMgr_RefreshRtcDate(void)
{
    return RTC_ReadDate(g_FriendRtcDate);
}

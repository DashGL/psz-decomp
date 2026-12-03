// FUN_020c7824 - readable. matched: src/arm9/FUN_020c7824.c
/* Return elapsed milliseconds derived from OS_GetTick after asserting tick availability. */
#include "psz_upper_v2.h"

u64 GsTime_GetCurrentMs(void)
{
    if (Upper2_OsIsTickAvailable() != 1)
        Upper2_AssertFailed(g_GsTickAvailExpr, g_GsPlatformUtilFileName, g_GsCurrentTimeFuncName, GS_TIME_MS_LINE);
    return (Upper2_OsGetTick() << 6) / GS_TICK_TO_MS_DIV;
}

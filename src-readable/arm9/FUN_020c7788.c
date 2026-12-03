// FUN_020c7788 - readable. matched: src/arm9/FUN_020c7788.c
/* Return elapsed seconds derived from OS_GetTick, optionally storing the value via out_sec. */
#include "psz_upper_v2.h"

u32 GsTime_GetCurrentSec(u32 *out_sec)
{
    if (Upper2_OsIsTickAvailable() != 1)
        Upper2_AssertFailed(g_GsTickAvailExpr, g_GsTimerFileName, g_GsTimeFuncName, GS_TIME_SEC_LINE);
    {
        u32 elapsed_sec = (Upper2_OsGetTick() << 6) / GS_TICK_TO_SEC_DIV;
        if (out_sec)
            *out_sec = elapsed_sec;
        return elapsed_sec;
    }
}

// FUN_020c09a4 - readable. matched: src/arm9/FUN_020c09a4.c
/* Return 1 when the signed Wi-Fi signal history sum drops below -10, else 0. */
#include <psz_engine_ext.h>

s32 WifiSignalHistory_IsWeak(void)
{
    if (WifiSignalHistory_Sum() < WIFI_SIGNAL_WEAK_THRESHOLD)
        return 1;
    return 0;
}

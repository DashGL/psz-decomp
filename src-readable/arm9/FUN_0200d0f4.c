// FUN_0200d0f4 - readable. matched: src/arm9/FUN_0200d0f4.c
/* Return 1 when network, session, and Wi-Fi subsystems all permit entering DS sleep mode. */
#include "psz_arm9_final_a.h"

int FaApp_CanEnterSleep(void)
{
    if (!FaNet_CheckSleepBlock())
        return 0;
    if (FaNetMgr_IsBusy(FaNetMgr_GetInstance()) == 1)
        return 0;
    if (FaWifi_CheckNoSleep() != 1)
        return 1;
    return 0;
}

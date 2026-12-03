// FUN_0202dbec - readable. matched: src/arm9/FUN_0202dbec.c
/* Start AP scanning when both BSSID and SSID filters are given, or stop scanning otherwise. */
#include <psz_nns_arm_v2.h>

s32 WCM_SearchIndexed(s32 bssid, s32 ssid, u32 option)
{
    if (!bssid || !ssid)
        return WCMi_SearchStop(bssid, ssid, option);
    return WCMi_SearchStart(bssid, ssid, option);
}

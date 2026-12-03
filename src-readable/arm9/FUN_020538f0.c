// FUN_020538f0 - readable. matched: src/arm9/FUN_020538f0.c
/* Compute a MAC- and seed-dispersed parent beacon interval in the 200..219 ms range. */
#include "psz_nitro_arm_v3.h"

u16 WM_GetDispersionBeaconPeriod(void)
{
    u8 mac_addr[8];
    u16 mac_sum;
    s32 idx;

    OS_GetMacAddress(mac_addr);
    {
        u8 *cursor = mac_addr;
        idx = 0;
        mac_sum = idx;
        for (; idx < 6; idx++)
            mac_sum += *cursor++;
    }
    mac_sum = N3_U16(N3_U16(mac_sum + g_OsSystemRandomSeed) * WM_DISPERSION_BEACON_MULT);
    return (mac_sum % WM_DISPERSION_BEACON_MOD) + WM_DISPERSION_BEACON_BASE;
}

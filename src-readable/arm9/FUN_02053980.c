// FUN_02053980 - readable. matched: src/arm9/FUN_02053980.c
/* Compute a MAC- and seed-dispersed channel scan interval in the 30..39 ms range. */
#include "psz_nitro_arm_v3.h"

u16 WM_GetDispersionScanPeriod(void)
{
    u8 mac_addr[8];
    s32 idx;
    u16 mac_sum;

    OS_GetMacAddress(mac_addr);
    idx = 0;
    mac_sum = 0;
    for (; idx < 6; idx++)
        mac_sum += mac_addr[idx];
    mac_sum += g_OsSystemRandomSeed;
    mac_sum *= WM_DISPERSION_SCAN_MULT;
    return (mac_sum % WM_DISPERSION_SCAN_MOD) + WM_DISPERSION_SCAN_BASE;
}

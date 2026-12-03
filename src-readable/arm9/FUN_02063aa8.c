// FUN_02063aa8 - readable. matched: src/arm9/FUN_02063aa8.c
/* Compute a MAC- and random-seed-dispersed Multiboot timing offset in the 0..19 range. */
#include "psz_nitro_arm_v3.h"

u32 MBi_CalcDispersionOffset(void)
{
    u8 mac_addr[8];
    s32 idx;
    u32 mac_sum;

    OS_GetMacAddress(mac_addr);
    idx = 0;
    mac_sum = 0;
    for (; idx < 6; idx++)
        mac_sum += mac_addr[idx];
    return ((mac_sum + g_OsSystemRandomSeed) * WM_DISPERSION_BEACON_MULT) % WM_DISPERSION_BEACON_MOD;
}

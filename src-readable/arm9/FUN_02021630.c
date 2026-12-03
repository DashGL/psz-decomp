// FUN_02021630 - readable. matched: src/arm9/FUN_02021630.c
/* Compare two 6-byte MAC addresses as three 16-bit halfwords; returns 0 if equal, 1 if different. */
#include "psz_nns_arm_v3.h"

s32 CPSi_CompareMacAddr(const u16 *mac_a, const u16 *mac_b)
{
    s32 idx;

    for (idx = 0; idx < CPS_ETH_MAC_HALF_WORDS; idx++) {
        if (*mac_a++ != *mac_b++)
            return 1;
    }
    return 0;
}

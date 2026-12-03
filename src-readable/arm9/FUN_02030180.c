// FUN_02030180 - readable. matched: src/arm9/FUN_02030180.c
/* Compare two 6-byte wireless BSSID / MAC addresses and return 1 if identical, else 0. */
#include "psz_arm_tail_v1.h"

int WCMi_CompareBssid(const u8 *bssid_a, const u8 *bssid_b)
{
    int idx;

    for (idx = 0; idx < WCM_BSSID_LEN; idx++)
        if (bssid_a[idx] != bssid_b[idx])
            return 0;
    return 1;
}

// FUN_020c52b8 - readable. matched: src/arm9/FUN_020c52b8.c
/* Decrypt a DS Protect code region delimited by a leading/trailing marker word, then flush DCache and invalidate ICache. */
#include "psz_arm9_final_d.h"

void FdDsProtect_DecryptRegion(u32 *region_start)
{
    u8 key[FD_DSPROTECT_KEY_LEN];
    int idx;
    u32 marker = region_start[-1];
    u32 byte_len;

    for (idx = 0; idx < FD_DSPROTECT_KEY_LEN; idx++) {
        key[idx] = FD_AS_U8(marker >> ((idx % 4) * 8));
        if (idx % 15 == 0)
            key[idx] ^= FD_DSPROTECT_KEY_FLIP_MASK;
    }
    byte_len = 0;
    while (marker != region_start[byte_len])
        byte_len++;
    byte_len <<= 2;
    if (byte_len)
        FdDsProtect_DecryptBuffer(key, region_start, region_start, byte_len);
    DC_FlushRange(region_start, byte_len);
    FdIc_InvalidateRange(region_start, byte_len);
}

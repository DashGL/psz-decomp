// FUN_020c5380 - readable. matched: src/arm9/FUN_020c5380.c
/* Encrypt a DS Protect code region scanning backward from its trailing marker word, then flush DCache and invalidate ICache. */
#include "psz_arm9_final_d.h"

void FdDsProtect_EncryptRegion(u32 *region_end)
{
    u8 key[FD_DSPROTECT_KEY_LEN];
    int idx;
    u32 marker = region_end[1];
    u32 byte_len;

    for (idx = 0; idx < FD_DSPROTECT_KEY_LEN; idx++) {
        key[idx] = FD_AS_U8(marker >> ((idx % 4) * 8));
        if (idx % 15 == 0)
            key[idx] ^= FD_DSPROTECT_KEY_FLIP_MASK;
    }
    while (*region_end != marker)
        --region_end;
    byte_len = 0;
    while (region_end[byte_len + 1] != marker)
        byte_len++;
    byte_len <<= 2;
    if (byte_len)
        FdDsProtect_EncryptBuffer(key, region_end + 1, region_end + 1, byte_len);
    DC_FlushRange(region_end + 1, byte_len);
    FdIc_InvalidateRange(region_end + 1, byte_len);
}

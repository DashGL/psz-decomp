// FUN_0201342c - readable. matched: src/arm9/FUN_0201342c.c
/* Fetch a 16-bit entry from a contiguous NitroSystem G2D lookup table. */
#include <psz_sdk_arm_v2.h>

u32 NNSi_G2dGetTableU16(const u16 *entry_tbl, u32 entry_idx)
{
    return entry_tbl[entry_idx];
}

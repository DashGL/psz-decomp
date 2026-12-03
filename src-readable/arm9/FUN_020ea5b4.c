// FUN_020ea5b4 - readable. matched: src/arm9/FUN_020ea5b4.c
/* Read an NVRAM block into scratch storage and return 1 if it matches expected bytes. */
#include "psz_upper_v4.h"

s32 DwcNvram_VerifyBlock(const void *expected, u32 offset, u32 size, void *scratch)
{
    if (!Upper4_DwcNvram_ReadBlock(offset, size, scratch))
        return 0;
    if (!Upper4_MemCmp(expected, scratch, size))
        return 1;
    return 0;
}

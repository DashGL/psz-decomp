// FUN_020ea194 - readable. matched: src/arm9/FUN_020ea194.c
/* Return 1 if any byte in a 32-byte buffer is nonzero, else 0. */
#include "psz_upper_v4.h"

s32 DwcNet_IsNonZero32(const u8 *buf)
{
    s32 index;
    for (index = 0; index < DWC_NET_BUF32_LEN; index++)
        if (buf[index])
            return 1;
    return 0;
}

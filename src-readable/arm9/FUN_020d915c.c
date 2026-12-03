// FUN_020d915c - readable. matched: src/arm9/FUN_020d915c.c
/* Find the first NUL terminator within a byte span and return its 1-based length, or -1 if absent. */
#include "psz_upper_v3.h"

s32 SbServerList_FindNullTerm(const s8 *buf, s32 max_len)
{
    s32 idx;
    for (idx = 0; idx < max_len; idx++)
        if (!buf[idx])
            return idx + 1;
    return -1;
}

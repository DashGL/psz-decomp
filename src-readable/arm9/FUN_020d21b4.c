// FUN_020d21b4 - readable. matched: src/arm9/FUN_020d21b4.c
/* Locate the first 7-byte "\final\" frame terminator within a response buffer. */
#include "psz_upper_v8.h"

const s8 *Gstats_FindFinalTag(const s8 *text, u32 length)
{
    const s8 *cursor = text;
    s32 max_offset = UPPER8_TO_S32(length - GSTATS_FINAL_MIN_TAIL);
    if (max_offset > 0) {
        do {
            if (cursor[0] == '\\' && cursor[1] == 'f' && cursor[2] == 'i' && cursor[3] == 'n' && cursor[4] == 'a' && cursor[5] == 'l' && cursor[6] == '\\')
                return cursor;
            ++cursor;
        } while (UPPER8_TO_S32(cursor - text) < max_offset);
    }
    return 0;
}

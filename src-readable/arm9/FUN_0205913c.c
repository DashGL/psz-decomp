// FUN_0205913c - readable. matched: src/arm9/FUN_0205913c.c
/* Pack a 1-to-3-character archive name into a lowercased little-endian 32-bit key. */
#include "psz_nitro_arm_v3.h"

u32 FSi_StrToPackedName(const u8 *arc_name, s32 name_len)
{
    u32 packed_key = 0;
    if (name_len <= FS_ARCHIVE_NAME_MAX_LEN) {
        s32 idx;
        for (idx = 0; idx < name_len; idx++) {
            u32 ch = arc_name[idx];
            u32 folded;
            if (!ch)
                break;
            folded = ch - FS_ASCII_UPPER_A;
            if (folded <= FS_ASCII_ALPHA_SPAN)
                folded += FS_ASCII_LOWER_A;
            else
                folded += FS_ASCII_UPPER_A;
            packed_key |= folded << (idx * 8);
        }
    }
    return packed_key;
}

// FUN_0205879c - readable. matched: src/arm9/FUN_0205879c.c
/* Compare two ASCII byte strings case-insensitively up to max_len characters. */
#include "psz_nitro_arm_v3.h"

s32 FSi_StrNICmp(const u8 *lhs, const u8 *rhs, u32 max_len)
{
    u32 idx;
    u32 ch_lhs;
    u32 ch_rhs;

    for (idx = 0; idx < max_len; idx++) {
        ch_lhs = N3_U32(lhs[idx]) - FS_ASCII_UPPER_A;
        ch_rhs = N3_U32(rhs[idx]) - FS_ASCII_UPPER_A;
        if (ch_lhs <= FS_ASCII_ALPHA_SPAN)
            ch_lhs += FS_ASCII_CASE_DIFF;
        if (ch_rhs <= FS_ASCII_ALPHA_SPAN)
            ch_rhs += FS_ASCII_CASE_DIFF;
        if (ch_lhs != ch_rhs)
            return N3_S32(ch_lhs - ch_rhs);
    }
    return 0;
}

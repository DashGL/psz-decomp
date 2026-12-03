// FUN_02003f38 - readable. matched: src/arm9/FUN_02003f38.c
/* Compare up to max_len bytes of two NUL-terminated strings (strncmp), returning unsigned byte difference. */
#include "psz_arm_tail_v1.h"

s32 MSL_StrNCmp(u8 *str_a, u8 *str_b, u32 max_len)
{
    if (max_len) {
        do {
            u32 ch_b = *str_b++;
            u32 ch_a = *str_a++;
            if (ch_a != ch_b)
                return AT1_S32(ch_a - ch_b);
            if (!ch_a)
                break;
            max_len--;
        } while (max_len);
    }
    return 0;
}

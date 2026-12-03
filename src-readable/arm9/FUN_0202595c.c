// FUN_0202595c - readable. matched: src/arm9/FUN_0202595c.c
/* Parse an unsigned base-10 integer prefix from str and store the stop position in out_end. */
#include "psz_nns_arm_v3.h"

u32 CPSi_ParseDecU32(const u8 *str, const u8 **out_end)
{
    u32 value = 0;

    *out_end = str;
    for (;;) {
        u32 digit = NNS3_U8(*str - '0');
        if (digit > 9)
            break;
        value = value * 10 + digit;
        *out_end = ++str;
    }
    return value;
}

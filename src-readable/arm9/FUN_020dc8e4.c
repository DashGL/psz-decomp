// FUN_020dc8e4 - readable. matched: src/arm9/FUN_020dc8e4.c
/* Convert a single ASCII Base64 character into its 6-bit value, 0 for '=', or -1 if invalid. */
#include "psz_upper_v8.h"

s32 DwcBm_Base64CharToVal(u32 ch)
{
    if (ch >= 'A' && ch <= 'Z')
        return ch - 'A';
    if (ch >= 'a' && ch <= 'z')
        return UPPER8_BASE64_OFFSET(ch, 'a', 26);
    if (ch >= '0' && ch <= '9')
        return UPPER8_BASE64_OFFSET(ch, '0', 52);
    if (ch == '+')
        return 62;
    if (ch == '/')
        return 63;
    return -(ch != '=');
}

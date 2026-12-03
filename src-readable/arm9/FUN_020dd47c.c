// FUN_020dd47c - readable. matched: src/arm9/FUN_020dd47c.c
/* Parse a 12-digit decimal ASCII friend code string into a 64-bit integer, or 0 on invalid digit. */
#include "psz_upper_v8.h"

s64 DwcAcc_ParseFriendCode12(const char *digits)
{
    s64 total = 0;
    s64 place = 1;
    s32 idx;
    digits += DWC_ACC_FRIEND_CODE_DIGITS - 1;
    for (idx = 0; idx < DWC_ACC_FRIEND_CODE_DIGITS; idx++) {
        char ch = *(digits - idx);
        if (ch < '0' || ch > '9')
            return 0;
        total += (ch - '0') * place;
        place *= 10;
    }
    return total;
}

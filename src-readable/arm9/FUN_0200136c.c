// FUN_0200136c - readable. matched: src/arm9/FUN_0200136c.c
/* Compare up to count bytes of two ASCII strings case-insensitively (strncasecmp). */
#include <psz_sdk_arm_v3.h>

s32 MSL_StrNICmp(const char *lhs, const char *rhs, s32 count)
{
    s32 idx;

    for (idx = 0; idx < count; idx++) {
        char ch_l = SDK_V3_CHAR(MSL_ToLowerAscii(*lhs++));
        char ch_r = SDK_V3_CHAR(MSL_ToLowerAscii(*rhs++));
        if (ch_l < ch_r)
            return -1;
        if (ch_l > ch_r)
            return 1;
        if (!ch_l)
            return 0;
    }
    return 0;
}

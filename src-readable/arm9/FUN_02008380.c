// FUN_02008380 - readable. matched: src/arm9/FUN_02008380.c
/* Compare two NUL-terminated ASCII strings case-insensitively (strcasecmp). */
#include <psz_sdk_arm_v3.h>

s32 MSL_StrICmp(const char *lhs, const char *rhs)
{
    u8 ch_l;
    u8 ch_r;

    while (1) {
        ch_l = SDK_V3_U8(MSL_ToLowerAscii(*SDK_V3_CU8_PTR(lhs++)));
        ch_r = SDK_V3_U8(MSL_ToLowerAscii(*SDK_V3_CU8_PTR(rhs++)));
        if (ch_l < ch_r)
            return -1;
        if (ch_l > ch_r)
            return 1;
        if (!ch_l)
            return 0;
    }
}

// FUN_02005738 - readable. matched: src/arm9/FUN_02005738.c
/* Parse an unsigned long integer from a string in the given base, setting errno on overflow (strtoul). */
#include <psz_sdk_arm_v3.h>

unsigned long MSL_StrToULong(const char *str, char **endptr, s32 base)
{
    s32 chars_read, is_neg, overflow;
    MslInStringCtx stream;
    unsigned long parsed;

    stream.cursor = str;
    stream.chars_read = 0;
    parsed = MSL_StrToULongCore(base, MSL_INT_MAX_LIMIT, MSL_ReadStringChar, &stream, &chars_read, &is_neg, &overflow);
    if (endptr)
        *endptr = SDK_V3_CHAR_PTR(str) + chars_read;
    if (overflow) {
        parsed = MSL_ULONG_MAX;
        g_MslErrno = MSL_ERANGE;
    } else if (is_neg)
        parsed = -parsed;
    return parsed;
}

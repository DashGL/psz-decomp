// FUN_02005260 - readable. matched: src/arm9/FUN_02005260.c
/* Parse a double-precision float from a C string, setting errno to ERANGE on range errors (strtod). */
#include <psz_sdk_arm_v3.h>

double MSL_StrToDouble(const char *str, const char **endptr)
{
    s32 chars_read;
    s32 overflow;
    MslInStringCtx stream;
    double parsed;
    double magnitude;

    stream.chars_read = 0;
    stream.cursor = str;
    parsed = MSL_StrToLDoubleCore(MSL_INT_MAX_LIMIT, MSL_ReadStringChar, &stream, &chars_read, &overflow);
    if (endptr)
        *endptr = str + chars_read;
    magnitude = MSL_FAbs(parsed);
    if (overflow || (0.0 != parsed && (magnitude < MSL_DBL_MIN_NORMAL || magnitude > MSL_DBL_MAX_FINITE)))
        g_MslErrno = MSL_ERANGE;
    return parsed;
}

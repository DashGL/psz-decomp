// FUN_020e0a6c - readable. matched: src/arm9/FUN_020e0a6c.c
/* Format a separator-delimited key/value pair into a buffer and return its length. */
#include "psz_upper_v4.h"

u32 DwcCommon_FormatKeyValue(const char *key, const char *value, char *buf, s32 separator)
{
    OS_SNPrintf(buf, DWC_COMMON_KV_BUF_SIZE, g_DwcKeyValueFmt, separator, key, separator, value);
    return Upper4_StrLen(buf);
}

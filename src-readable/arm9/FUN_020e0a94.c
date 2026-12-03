// FUN_020e0a94 - readable. matched: src/arm9/FUN_020e0a94.c
/* Append a separator-delimited key/value pair to an existing NUL-terminated buffer. */
#include "psz_upper_v4.h"

void DwcCommon_AppendKeyValue(const char *key, const char *value, char *buf, s32 separator)
{
    char *tail = Upper4_StrChr(buf, 0);
    DwcCommon_FormatKeyValue(key, value, tail, separator);
    Upper4_StrLen(buf);
}

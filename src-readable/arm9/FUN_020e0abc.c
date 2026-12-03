// FUN_020e0abc - readable. matched: src/arm9/FUN_020e0abc.c
/* Search a delimited key/value string for key and copy its associated value into out. */
#include "psz_upper_v6.h"

s32 DwcCommon_GetValueForKey(const char *key_name, char *out_buf, const char *kv_str, s32 delim)
{
    char *cursor;
    char *val_end;
    s32 val_len;
    if (out_buf == 0)
        return -1;
    cursor = Upper6_StrChr(kv_str, delim);
    if (cursor == 0)
        return -1;
    do {
        if (crt_memcmp(cursor + 1, key_name, Upper6_StrLen(key_name)) == 0) {
            u32 key_len = Upper6_StrLen(key_name);
            if (UPPER6_KEY_DELIM_AT(cursor, key_len) == delim)
                break;
        }
        cursor = Upper6_StrChr(cursor + 1, delim);
        if (cursor == 0)
            return -1;
        cursor = Upper6_StrChr(cursor + 1, delim);
        if (cursor == 0)
            return -1;
    } while (1);
    cursor = Upper6_StrChr(cursor + 1, delim);
    if (cursor == 0)
        return -1;
    val_end = Upper6_StrChr(cursor + 1, delim);
    if (val_end)
        val_len = val_end - (cursor + 1);
    else
        val_len = Upper6_StrLen(cursor + 1);
    crt_strncpy(out_buf, cursor + 1, val_len);
    out_buf[val_len] = 0;
    return val_len;
}

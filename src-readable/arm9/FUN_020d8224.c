// FUN_020d8224 - readable. matched: src/arm9/FUN_020d8224.c
/* Retrieve a ServerBrowsing server key as a floating-point value, returning a default if absent. */
#include "psz_upper_v3.h"

double SbServer_GetFloatValue(void *server, const char *key_name, double default_val)
{
    const char *raw_str = SbServer_GetStringValue(server, key_name, 0);
    if (raw_str)
        default_val = Upper_StrToDouble(raw_str);
    return default_val;
}

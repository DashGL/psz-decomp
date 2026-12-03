// FUN_020d81b0 - readable. matched: src/arm9/FUN_020d81b0.c
/* Look up an integer key on an SBServer, handling "ping" specially and validating numeric text. */
#include "psz_upper_v8.h"

s32 Sb_ServerGetIntValue(SbServer *server, const char *key_name, s32 default_val)
{
    if (!server)
        return default_val;
    if (Upper8_StrCmp(key_name, g_SbPingKeyName) == 0)
        return Sb_ServerGetPing(server);
    const char *raw_str = Sb_ServerGetStringValue(server, key_name, 0);
    if (!raw_str)
        return default_val;
    s32 lead_ch = *UPPER8_AS_U8_PTR(*raw_str != '-' ? raw_str : raw_str + 1);
    if (UPPER8_IS_DIGIT_ASCII(lead_ch) == 0)
        return default_val;
    return Upper8_Atoi(raw_str);
}

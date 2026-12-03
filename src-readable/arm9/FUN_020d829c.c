// FUN_020d829c - readable. matched: src/arm9/FUN_020d829c.c
/* Return 0 if key_name is a reserved query terminator key, or 1 if it is a normal key. */
#include "psz_upper_v5.h"

s32 SbServer_IsValidKey(const char *key_name)
{
    SbExcludedKeyTable excluded = g_SbExcludedKeys;
    for (u32 key_idx = 0; key_idx < SB_EXCLUDED_KEY_COUNT; key_idx++) {
        if (!Upper5_StrCmp(key_name, excluded.names[key_idx]))
            return 0;
    }
    return 1;
}

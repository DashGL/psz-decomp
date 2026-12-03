// FUN_020d7790 - readable. matched: src/arm9/FUN_020d7790.c
/* Return 1 if the key name matches the reserved country or region QR2 keys. */
#include "psz_upper_v5.h"

s32 Qr2_IsReservedKeyName(const char *key_name)
{
    if (!Upper5_StrCmp(key_name, g_Qr2RegisteredKeys[QR2_COUNTRY_KEY_INDEX]) || !Upper5_StrCmp(key_name, g_Qr2RegionKeyName))
        return 1;
    return 0;
}

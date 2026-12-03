// FUN_020dd468 - readable. matched: src/arm9/FUN_020dd468.c
/* Format a 64-bit DWC friend key as a zero-padded 12-digit decimal string. */
#include "psz_upper_v3.h"

u32 DwcAcc_FormatFriendKey(char *out_str, u32 key_low, u32 key_high)
{
    return Upper_Snprintf(out_str, DWC_ACC_FRIEND_KEY_STR_LEN, g_DwcAccFriendKeyFmt, key_low, key_high);
}

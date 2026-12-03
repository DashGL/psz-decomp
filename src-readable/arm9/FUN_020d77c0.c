// FUN_020d77c0 - readable. matched: src/arm9/FUN_020d77c0.c
/* Store a custom QR2 key name in the global registered-key table for valid user key IDs (50..254). */
#include "psz_upper_v3.h"

void Qr2_RegisterKey(s32 key_id, u32 key_name)
{
    if (key_id >= QR2_USER_KEY_MIN && key_id <= QR2_USER_KEY_MAX)
        g_Qr2RegisteredKeyList[key_id] = key_name;
}

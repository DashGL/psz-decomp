// FUN_020e9140 - readable. matched: src/arm9/FUN_020e9140.c
/* Register built-in matchmaking keys and active custom option keys with QR2. */
#include "psz_upper_v6.h"

void DwcMatch_RegisterQr2Keys(s32 key_type, void *key_buf)
{
    s32 opt_idx;
    switch (key_type) {
    case 0:
        Upper6_Qr2_RegisterKey(key_buf, DWC_QR2_KEY_NUM_PLAYERS);
        Upper6_Qr2_RegisterKey(key_buf, DWC_QR2_KEY_MAX_PLAYERS);
        Upper6_Qr2_RegisterKey(key_buf, DWC_QR2_KEY_PID);
        Upper6_Qr2_RegisterKey(key_buf, DWC_QR2_KEY_MATCH_TYPE);
        Upper6_Qr2_RegisterKey(key_buf, DWC_QR2_KEY_RESERVED);
        Upper6_Qr2_RegisterKey(key_buf, DWC_QR2_KEY_MATCH_VER);
        Upper6_Qr2_RegisterKey(key_buf, DWC_QR2_KEY_EVAL);
        for (opt_idx = 0; opt_idx < DWC_MATCH_OPT_KEY_COUNT; opt_idx++) {
            if (g_DwcMatchOptKeys[opt_idx].key_id)
                Upper6_Qr2_RegisterKey(key_buf, g_DwcMatchOptKeys[opt_idx].key_id);
        }
        break;
    case 1:
    case 2:
        break;
    }
}

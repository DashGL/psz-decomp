// FUN_020e9058 - readable. matched: src/arm9/FUN_020e9058.c
/* Populate QR2 server-key responses for built-in DWC matchmaking keys and custom registered match keys. */
#include "psz_upper_v9.h"

void DwcMatch_Qr2ServerKeyCallback(s32 key_id, void *out_buf)
{
    switch (key_id) {
    case DWC_QR2_KEY_NUMPLAYERS:
        Qr2_BufferAddInt(out_buf, DwcMatch_GetControl()->num_entry);
        return;
    case DWC_QR2_KEY_MAXPLAYERS:
        Qr2_BufferAddInt(out_buf, DwcMatch_GetControl()->max_entry);
        return;
    case DWC_QR2_KEY_PID:
        Qr2_BufferAddInt(out_buf, DwcMatch_GetControl()->profile_id);
        return;
    case DWC_QR2_KEY_MATCH_TYPE:
        Qr2_BufferAddInt(out_buf, DwcMatch_GetControl()->match_type);
        return;
    case DWC_QR2_KEY_GAME_KEY:
        Qr2_BufferAddInt(out_buf, DwcMatch_GetControl()->game_key_val);
        return;
    case DWC_QR2_KEY_VERSION:
        Qr2_BufferAddInt(out_buf, DWC_MATCH_CMD_VERSION);
        return;
    case DWC_QR2_KEY_EVAL_FLAG:
        Qr2_BufferAddInt(out_buf, 1);
        return;
    default:
        key_id -= DWC_MATCH_KEY_BASE_ID;
        if (key_id < 0 || key_id >= DWC_MATCH_KEY_MAX_COUNT)
            return;
        if (!g_DwcMatchKeyTable[key_id].key_id)
            return;
        if (g_DwcMatchKeyTable[key_id].is_string) {
            Qr2_BufferAddString(out_buf, g_DwcMatchKeyTable[key_id].value_ptr);
            return;
        }
        Qr2_BufferAddInt(out_buf, UPPER9_DEREF_S32(g_DwcMatchKeyTable[key_id].value_ptr));
        return;
    }
}

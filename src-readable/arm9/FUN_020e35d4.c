// FUN_020e35d4 - readable. matched: src/arm9/FUN_020e35d4.c
/* Register or update an integer matchmaking QR2 key entry in g_DwcMatchKeyTable and return its key ID. */
#include "psz_upper_v9.h"

u32 DwcMatch_AddIntKey(u32 key_id, const char *key_name, void *value_ptr)
{
    if (!key_name || !value_ptr)
        return 0;
    if (key_id >= DWC_MATCH_KEY_BASE_ID && g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].key_id) {
        if (g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].key_name &&
            Upper9_StrCmp(g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].key_name, key_name))
            return 0;
    } else {
        key_id = DwcMatch_AllocKeyId();
        if (!key_id)
            return 0;
    }
    g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].key_id = UPPER9_TO_U8(key_id);
    g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].is_string = 0;
    g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID]._pad02 = 0;
    if (g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].key_name)
        Dwc_Free(DWC_MATCH_ALLOC_TYPE, g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].key_name, 0);
    g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].key_name = Dwc_Alloc(DWC_MATCH_ALLOC_TYPE, Upper9_StrLen(key_name) + 1);
    if (!g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].key_name) {
        DwcMatch_SetError(9, DWC_MATCH_ERR_ALLOC);
        return 0;
    }
    Upper9_StrCpy(g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].key_name, key_name);
    g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].value_ptr = value_ptr;
    Qr2_RegisterKey(key_id, g_DwcMatchKeyTable[key_id - DWC_MATCH_KEY_BASE_ID].key_name);
    return key_id;
}

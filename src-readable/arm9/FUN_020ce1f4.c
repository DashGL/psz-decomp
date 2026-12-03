// FUN_020ce1f4 - readable. matched: src/arm9/FUN_020ce1f4.c
/* Look up a key in a sorted GP info key/value array and store its value pointer in out_value. */
#include "psz_upper_v7.h"

s32 Gpi_GetKeyValuePair(GpiConnection **conn_ptr, GsArray *kv_array, const char *key_name, void **out_value)
{
    GpiInfoKeyVal lookup_pair;
    s32 pair_idx;
    if (!key_name) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrInvalidKeyName);
        return GP_ERR_PARAM;
    }
    lookup_pair.key = GsStr_Dup(key_name);
    pair_idx = GsArray_Search(kv_array, &lookup_pair, UPPER7_FN_TO_VOIDPTR(Gpi_CompareInfoKey), 0, 1);
    if (pair_idx != -1) {
        GpiInfoKeyVal *entry = GsArray_Nth(kv_array, pair_idx);
        *out_value = entry->value;
    }
    GsMem_Free(lookup_pair.key);
    lookup_pair.key = 0;
    return GP_ERR_OK;
}

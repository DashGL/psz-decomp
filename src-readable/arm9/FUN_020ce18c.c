// FUN_020ce18c - readable. matched: src/arm9/FUN_020ce18c.c
/* Replace the duplicated value string for an existing key in a sorted GP info key/value array. */
#include "psz_upper_v7.h"

s32 Gpi_SetKeyValuePair(GpiConnection **conn_ptr, GsArray *kv_array, const char *key_name, const char *new_value)
{
    GpiInfoKeyVal lookup_pair;
    s32 pair_idx;
    if (!key_name) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrInvalidKeyName);
        return GP_ERR_PARAM;
    }
    lookup_pair.key = GsStr_Dup(key_name);
    if ((pair_idx = GsArray_Search(kv_array, &lookup_pair, UPPER7_FN_TO_VOIDPTR(Gpi_CompareInfoKey), 0, 1)) != -1) {
        GpiInfoKeyVal *entry = GsArray_Nth(kv_array, pair_idx);
        GsMem_Free(entry->value);
        entry->value = GsStr_Dup(new_value);
    }
    GsMem_Free(lookup_pair.key);
    lookup_pair.key = 0;
    return GP_ERR_OK;
}

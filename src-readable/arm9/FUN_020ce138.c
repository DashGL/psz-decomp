// FUN_020ce138 - readable. matched: src/arm9/FUN_020ce138.c
/* Duplicate key and value strings and insert the pair sorted into a GP info key/value array. */
#include "psz_upper_v7.h"

s32 Gpi_AddKeyValuePair(GpiConnection **conn_ptr, GsArray *kv_array, const char *key_name, const char *key_value)
{
    GpiInfoKeyVal kv_pair;
    if (!key_name) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrInvalidKeyNameAlt);
        return GP_ERR_PARAM;
    }
    if (!key_value) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrInvalidKeyValue);
        return GP_ERR_PARAM;
    }
    kv_pair.key = GsStr_Dup(key_name);
    kv_pair.value = GsStr_Dup(key_value);
    GsArray_InsertSorted(kv_array, &kv_pair, Gpi_CompareInfoKey);
    return GP_ERR_OK;
}

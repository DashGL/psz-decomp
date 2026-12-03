// FUN_020ce250 - readable. matched: src/arm9/FUN_020ce250.c
/* Serialize the GameSpy GP extended status key-value DArray into a newly allocated Base64-encoded string. */
#include "psz_game_v10.h"

int GpStatus_SerializeKeyValues(G10GpConn *conn, char **out_str)
{
    G10GpConnInner *inner = conn->inner;
    char header[64];
    char *cursor;
    u32 total_len = 0;
    int pair_count, idx;

    pair_count = G10_DArrayLength(inner->kv_darray);
    G10_Sprintf(header, G10_GpKvHeaderFmt, pair_count);
    for (idx = 0; idx < pair_count; idx++) {
        G10GpKvPair *pair = G10_DARRAY_NTH_AS(G10GpKvPair, inner->kv_darray, idx);
        const char *key = pair->key;
        u32 key_len = G10_B64_ENCODED_LEN(G10_AS_U32(G10_StrLen(key)));
        const char *val = pair->value;
        u32 val_len = G10_B64_ENCODED_LEN(G10_AS_U32(G10_StrLen(val)));
        total_len += key_len + 2 + val_len;
    }
    *out_str = G10_GsMalloc(total_len + G10_AS_U32(G10_StrLen(header)) + 1);
    if (!*out_str) {
        G10_GpSetErrorString(conn, G10_GpErrOutOfMemKv);
        return G10_GP_RESULT_MEM_ERROR;
    }
    cursor = *out_str + G10_Sprintf(*out_str, header);
    for (idx = 0; idx < pair_count; idx++) {
        G10GpKvPair *pair = G10_DARRAY_NTH_AS(G10GpKvPair, inner->kv_darray, idx);
        const char *str;
        G10_StrCat(cursor, G10_GpKvDelim);
        cursor++;
        str = pair->key;
        G10_GsBase64Encode(str, cursor, G10_StrLen(str), 2);
        str = pair->key;
        cursor += G10_B64_ENCODED_LEN(G10_AS_U32(G10_StrLen(str)));
        G10_StrCat(cursor, G10_GpKvDelim);
        cursor++;
        str = pair->value;
        G10_GsBase64Encode(str, cursor, G10_StrLen(str), 2);
        str = pair->value;
        cursor += G10_B64_ENCODED_LEN(G10_AS_U32(G10_StrLen(str)));
    }
    return G10_GP_RESULT_OK;
}

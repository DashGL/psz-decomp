// FUN_020d803c - readable. matched: src/arm9/FUN_020d803c.c
/* Append a QR2 key ID byte to a ServerBrowsing query engine's query-key list if space remains. */
#include "psz_upper_v3.h"

void SbQueryEngine_AddQueryKey(SbQueryEngine *engine, u32 key_id)
{
    s32 key_count = engine->num_query_keys;
    if (key_count < SB_QUERY_KEYS_MAX) {
        engine->num_query_keys = UPPER_TO_U32(key_count) + 1;
        engine->query_keys[UPPER_TO_U32(key_count)] = key_id;
    }
}

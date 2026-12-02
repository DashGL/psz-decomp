// FUN_02072f94 - readable. matched: src/arm9/FUN_02072f94.c
/* Free the network session cache buffer and zero all 16 cached entry IDs and flags. */
#include <psz_gameplay_v3.h>

void NetSessionCache_Reset(NetSessionCache *cache)
{
    s32 idx;
    if (cache->buffer) {
        Gp3_FreeRaw(cache->buffer);
        cache->buffer = 0;
    }
    cache->count = 0;
    for (idx = 0; idx < NET_SESSION_CACHE_SLOTS; idx++) {
        cache->entries[idx] = 0;
        cache->entry_flags[idx] = 0;
    }
}

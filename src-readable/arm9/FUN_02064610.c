// FUN_02064610 - readable. matched: src/arm9/FUN_02064610.c
/* Search the 4-entry MBCacheList for a ready cache entry covering [src_addr, src_addr+size) and copy. */
#include "psz_nitro_arm_v5.h"

s32 MBi_ReadFromCache(MBCacheList *cache, u32 src_addr, void *dst, u32 size)
{
    s32 found = 0;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    MBCacheEntry *entry = cache->entries;
    for (; entry < &cache->entries[MB_CACHE_ENTRY_COUNT]; entry++) {
        if (entry->state >= MB_CACHE_STATE_READY) {
            s32 rel_off = src_addr - entry->src_addr;
            if (rel_off >= 0 && N5_U32(rel_off + size) <= entry->size) {
                MI_CpuCopy8(entry->ptr + rel_off, dst, size);
                cache->lifetime = 0;
                found = 1;
                break;
            }
        }
    }
    OS_RestoreInterrupts(prev_irq);
    return found;
}

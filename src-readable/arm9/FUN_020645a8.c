// FUN_020645a8 - readable. matched: src/arm9/FUN_020645a8.c
/* Register a segment cache block in the first free slot of the 4-entry MBCacheList, or halt if full. */
#include "psz_nitro_arm_v5.h"

OSIntrMode MBi_RegisterCache(MBCacheList *cache, u32 src_addr, u32 size, u8 *ptr, u32 state)
{
    MBCacheEntry *entry_end;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    MBCacheEntry *entry = cache->entries;
    entry_end = &cache->entries[MB_CACHE_ENTRY_COUNT];
    for (;;) {
        if (entry >= entry_end)
            OS_Terminate();
        if (!entry->state) {
            entry->src_addr = src_addr;
            entry->size = size;
            entry->ptr = ptr;
            entry->state = state;
            break;
        }
        entry++;
    }
    return OS_RestoreInterrupts(prev_irq);
}

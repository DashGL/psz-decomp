// FUN_020c3be0 - readable. matched: src/arm9/FUN_020c3be0.c
/* Reset all transient (status == 1) VramNodes across all 3x8 banks and reset bank heads. */
#include <psz_engine.h>

void VramNodePool_FreeTransient(VramNodePool *pool)
{
    s32 bank_idx;
    s32 slot_idx;

    for (bank_idx = 0; bank_idx < VRAM_BANK_COUNT; bank_idx++) {
        for (slot_idx = 0; slot_idx < VRAM_SLOTS_PER_BANK; slot_idx++) {
            if (pool->banks[bank_idx][slot_idx].status == VRAM_NODE_CAT_TRANSIENT)
                VramNode_Reset(&pool->banks[bank_idx][slot_idx]);
        }
        pool->bank_heads[bank_idx] = pool->banks;
    }
}

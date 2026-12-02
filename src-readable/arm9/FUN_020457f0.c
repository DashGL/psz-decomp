// FUN_020457f0 - readable. matched: src/arm9/FUN_020457f0.c
// Resets and allocates four 8 KiB item/mag dynamic model scratch buffers and clears their slot state.

#include <psz_effect.h>

extern void *g_ItemPoolBases[];
extern void *g_ItemPoolCursors[];
extern ItemIdKey g_ItemPoolKeys[];
extern u32 g_ItemPoolResPtrs[][EFFECT_RES_SLOT_COUNT];

void ItemModelPool_Init(void) {
    int slot;
    int res;

    ItemModelPool_Reset();
    for (slot = 0; slot < ITEM_CACHE_SLOT_COUNT; slot++) {
        g_ItemPoolBases[slot] = psz_alloc_array_aligned(ITEM_MODEL_POOL_BYTES, ITEM_POOL_ALIGN);
        g_ItemPoolCursors[slot] = g_ItemPoolBases[slot];
        ItemIdKey_Clear(&g_ItemPoolKeys[slot]);
        for (res = 0; res < EFFECT_RES_SLOT_COUNT; res++)
            g_ItemPoolResPtrs[slot][res] = 0;
    }
}

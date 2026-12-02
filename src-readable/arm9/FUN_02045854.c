// FUN_02045854 - readable. matched: src/arm9/FUN_02045854.c
// Frees all 4 item/mag model scratch buffers, resets their keys to 0xff, and zeroes resource pointers.

#include <psz_effect.h>

extern void *g_ItemPoolBases[ITEM_CACHE_SLOT_COUNT];
extern void *g_ItemPoolCursors[ITEM_CACHE_SLOT_COUNT];
extern ItemIdKey g_ItemPoolKeys[ITEM_CACHE_SLOT_COUNT];
extern u32 g_ItemPoolResPtrs[ITEM_CACHE_SLOT_COUNT][EFFECT_RES_SLOT_COUNT];

void ItemModelPool_Reset(void) {
    int slot;
    int res;

    for (slot = 0; slot < ITEM_CACHE_SLOT_COUNT; slot++) {
        if (g_ItemPoolBases[slot]) {
            psz_delete_array(g_ItemPoolBases[slot]);
            g_ItemPoolBases[slot] = 0;
        }
        g_ItemPoolCursors[slot] = g_ItemPoolBases[slot];
        ItemIdKey_Clear(&g_ItemPoolKeys[slot]);
        for (res = 0; res < EFFECT_RES_SLOT_COUNT; res++)
            g_ItemPoolResPtrs[slot][res] = 0;
    }
}

// FUN_02045a38 - readable. matched: src/arm9/FUN_02045a38.c
// Frees all 4 dual-hand weapon model scratch buffers, clears their keys, and zeroes resource pointers.

#include <psz_effect.h>

extern void *g_WeaponPoolBases[ITEM_CACHE_SLOT_COUNT];
extern void *g_WeaponPoolCursors[ITEM_CACHE_SLOT_COUNT];
extern ItemIdKey g_WeaponPoolKeys[ITEM_CACHE_SLOT_COUNT][2];
extern u32 g_WeaponPoolResPtrs[ITEM_CACHE_SLOT_COUNT][EFFECT_RES_SLOT_COUNT][2];

void WeaponModelPool_Reset(void) {
    int slot;
    for (slot = 0; slot < ITEM_CACHE_SLOT_COUNT; slot++) {
        int hand;
        if (g_WeaponPoolBases[slot]) {
            psz_delete_array(g_WeaponPoolBases[slot]);
            g_WeaponPoolBases[slot] = 0;
        }
        g_WeaponPoolCursors[slot] = g_WeaponPoolBases[slot];
        for (hand = 0; hand < 2; hand++)
            ItemIdKey_Clear(&g_WeaponPoolKeys[slot][hand]);
        {
            int res;
            int sub;
            for (res = 0; res < EFFECT_RES_SLOT_COUNT; res++) {
                for (sub = 0; sub < 2; sub++)
                    g_WeaponPoolResPtrs[slot][res][sub] = 0;
            }
        }
    }
}

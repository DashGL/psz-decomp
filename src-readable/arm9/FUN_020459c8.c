// FUN_020459c8 - readable. matched: src/arm9/FUN_020459c8.c
// Resets and allocates four 11,520-byte dual-hand weapon model scratch buffers and clears slot state.

#include <psz_effect.h>

extern void *g_WeaponPoolBases[];
extern void *g_WeaponPoolCursors[];
extern ItemIdKey g_WeaponPoolKeys[ITEM_CACHE_SLOT_COUNT][2];
extern u32 g_WeaponPoolResPtrs[ITEM_CACHE_SLOT_COUNT][EFFECT_RES_SLOT_COUNT][2];

void WeaponModelPool_Init(void) {
    int slot;
    int hand;
    int res;
    int sub;

    WeaponModelPool_Reset();
    for (slot = 0; slot < ITEM_CACHE_SLOT_COUNT; slot++) {
        g_WeaponPoolBases[slot] = psz_alloc_array_aligned(WEAPON_MODEL_POOL_BYTES, ITEM_POOL_ALIGN);
        g_WeaponPoolCursors[slot] = g_WeaponPoolBases[slot];
        for (hand = 0; hand < 2; hand++)
            ItemIdKey_Clear(&g_WeaponPoolKeys[slot][hand]);
        for (res = 0; res < EFFECT_RES_SLOT_COUNT; res++) {
            for (sub = 0; sub < 2; sub++)
                g_WeaponPoolResPtrs[slot][res][sub] = 0;
        }
    }
}

// FUN_02045aac - readable. matched: src/arm9/FUN_02045aac.c
// Resets a valid dual-hand weapon model pool slot if its cached primary key does not match.

#include <psz_effect.h>

extern ItemIdKey g_WeaponPoolKeys[][2];
extern void *g_WeaponPoolBases[];
extern void *g_WeaponPoolCursors[];
extern u32 g_WeaponPoolResPtrs[][EFFECT_RES_SLOT_COUNT][2];

void WeaponModelPool_Invalidate(int slot, ItemIdKey *key) {
    if (ItemSlot_IsValid(slot)) {
        ItemIdKey *slot_keys = g_WeaponPoolKeys[slot];
        if (!ItemIdKey_Equals(key, slot_keys)) {
            int i;
            int hand;
            g_WeaponPoolCursors[slot] = g_WeaponPoolBases[slot];
            for (i = 0; i < 2; i++)
                ItemIdKey_Clear(&slot_keys[i]);
            for (i = 0; i < EFFECT_RES_SLOT_COUNT; i++) {
                for (hand = 0; hand < 2; hand++)
                    g_WeaponPoolResPtrs[slot][i][hand] = 0;
            }
        }
    }
}

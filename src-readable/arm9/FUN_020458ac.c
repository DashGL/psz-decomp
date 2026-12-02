// FUN_020458ac - readable. matched: src/arm9/FUN_020458ac.c
// Resets an item model pool slot's cursor, key, and resource pointers if its cached key does not match.

#include <psz_effect.h>

extern void *g_ItemPoolBases[];
extern void *g_ItemPoolCursors[];
extern ItemIdKey g_ItemPoolKeys[];
extern u32 g_ItemPoolResPtrs[][EFFECT_RES_SLOT_COUNT];

void ItemModelPool_Invalidate(int slot, ItemIdKey *key) {
    ItemIdKey *slot_key = &g_ItemPoolKeys[slot];
    if (ItemIdKey_Equals(key, slot_key) == 0) {
        int res;
        g_ItemPoolCursors[slot] = g_ItemPoolBases[slot];
        ItemIdKey_Clear(slot_key);
        for (res = 0; res < EFFECT_RES_SLOT_COUNT; res++)
            g_ItemPoolResPtrs[slot][res] = 0;
    }
}

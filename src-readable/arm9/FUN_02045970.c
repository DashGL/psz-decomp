// FUN_02045970 - readable. matched: src/arm9/FUN_02045970.c
// Stores a 4-byte ItemIdKey into a valid item model pool slot.

#include <psz_effect.h>

extern ItemIdKey g_ItemPoolKeys[];

void ItemModelPool_SetSlotKey(u32 slot, const ItemIdKey *key) {
    if (ItemSlot_IsValid(slot))
        ItemIdKey_Copy(&g_ItemPoolKeys[slot], key);
}

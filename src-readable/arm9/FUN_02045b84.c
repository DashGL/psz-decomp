// FUN_02045b84 - readable. matched: src/arm9/FUN_02045b84.c
// Stores a 4-byte weapon ItemIdKey into a valid weapon pool slot and hand (0..1).

#include <psz_effect.h>

extern ItemIdKey g_WeaponPoolKeys[][2];

void WeaponModelPool_SetSlotKey(int slot, const ItemIdKey *key, int hand) {
    if (ItemSlot_IsValid(slot) && hand >= 0 && hand <= 1)
        ItemIdKey_Copy(&g_WeaponPoolKeys[slot][hand], key);
}

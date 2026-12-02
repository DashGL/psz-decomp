// FUN_02045b1c - readable. matched: src/arm9/FUN_02045b1c.c
// Returns 1 if slot and hand (0..1) are valid and the cached weapon key matches key.

#include <psz_effect.h>

extern ItemIdKey g_WeaponPoolKeys[][2];

int WeaponModelPool_MatchesSlot(int slot, const ItemIdKey *key, int hand) {
    int result = 0;
    if (ItemSlot_IsValid(slot) && hand >= 0 && hand <= 1)
        result = ItemIdKey_Equals(key, &g_WeaponPoolKeys[slot][hand]);
    return result;
}

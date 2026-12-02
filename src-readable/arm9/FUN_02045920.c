// FUN_02045920 - readable. matched: src/arm9/FUN_02045920.c
// Returns 1 if slot is valid and its cached ItemIdKey matches key.

#include <psz_effect.h>

extern ItemIdKey g_ItemPoolKeys[];

int ItemModelPool_MatchesSlot(int slot, const ItemIdKey *key) {
    int result = 0;
    if (ItemSlot_IsValid(slot))
        result = ItemIdKey_Equals(key, &g_ItemPoolKeys[slot]);
    return result;
}

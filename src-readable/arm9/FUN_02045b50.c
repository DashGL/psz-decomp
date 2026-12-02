// FUN_02045b50 - readable. matched: src/arm9/FUN_02045b50.c
// Returns the cached sub-resource pointer word for a valid weapon pool slot, res_idx, and hand (0..1).

#include <psz_effect.h>

extern u32 g_WeaponPoolResPtrs[][EFFECT_RES_SLOT_COUNT][2];

u32 WeaponModelPool_GetResPtr(int slot, int res_idx, int hand) {
    u32 result = 0;
    if (ItemSlot_IsValid(slot) && hand >= 0 && hand <= 1)
        result = g_WeaponPoolResPtrs[slot][res_idx][hand];
    return result;
}

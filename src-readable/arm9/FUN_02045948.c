// FUN_02045948 - readable. matched: src/arm9/FUN_02045948.c
// Returns the cached resource pointer word for a valid item pool slot and sub-resource index (0..6).

#include <psz_effect.h>

extern u32 g_ItemPoolResPtrs[][EFFECT_RES_SLOT_COUNT];

u32 ItemModelPool_GetResPtr(int slot, int res_idx) {
    u32 result = 0;
    if (ItemSlot_IsValid(slot))
        result = g_ItemPoolResPtrs[slot][res_idx];
    return result;
}

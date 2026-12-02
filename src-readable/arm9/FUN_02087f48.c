// FUN_02087f48 - readable. matched: src/arm9/FUN_02087f48.c
/* Map slot_idx in [0, 4) through the 4-entry halfword lookup table, defaulting to 0x7fff. */
#include <psz_save.h>

extern const u16 g_SaveSlotLookupTable[];

u32 SaveSlotView_GetTableValue(void *ctx, s32 slot_idx)
{
    u32 mapped_val = SAVE_SLOT_TABLE_DEFAULT;

    if (slot_idx >= 0 && slot_idx < SAVE_SLOT_TABLE_COUNT)
        mapped_val = g_SaveSlotLookupTable[slot_idx];
    return mapped_val;
}

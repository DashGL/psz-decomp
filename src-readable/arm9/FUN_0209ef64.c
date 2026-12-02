// FUN_0209ef64 - readable. matched: src/arm9/FUN_0209ef64.c
/* Find the first unused slot index [0..2] whose type_id is zero, or 3 if full. */
#include <psz_world_fx.h>

u32 WorldFxSlotMgr_FindFreeSlot(WorldFxSlotArray *slot_arr)
{
    u32 slot_idx = 0;

    for (; slot_idx < WORLDFX_SLOT_ARRAY_LEN; slot_idx++) {
        if (!slot_arr->slots[slot_idx].type_id)
            break;
    }
    return slot_idx;
}

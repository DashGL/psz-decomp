// FUN_020bee50 - readable. matched: src/arm9/FUN_020bee50.c
/* Resolve a packed (generation << 16 | index) collision handle to its ColSlot pointer, or NULL. */
#include <psz_engine_ext.h>

ColSlot *ColTable_LookupSlot(ColSlot *slot_array, u32 handle)
{
    s32 slot_idx;

    if (handle != COL_HANDLE_INVALID) {
        slot_idx = EXT_COL_HANDLE_IDX(handle);
        if (slot_idx >= 0 && slot_idx < COL_SLOT_COUNT) {
            slot_array += slot_idx;
            if (slot_array->generation == EXT_COL_HANDLE_GEN(handle))
                return slot_array;
        }
    }
    return 0;
}

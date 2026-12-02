// FUN_020bee0c - readable. matched: src/arm9/FUN_020bee0c.c
/* Sweep all 100 collision slots, unlinking populated slots and releasing any marked pending_free. */
#include <psz_engine_ext.h>

void ColTable_PurgePending(ColSlot *slot_array)
{
    ColSlot *cur = slot_array;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < COL_SLOT_COUNT; slot_idx++, cur++) {
        s32 check_flag = !EXT_VOLATILE_LOAD_PTR(cur);

        if (check_flag == 0) {
            ColSlot_UnlinkLinks(cur);
            check_flag = !!EXT_VOLATILE_LOAD_S8(cur);
            if (check_flag)
                ColTable_ReleaseSlot(slot_array, cur);
        }
    }
}

// FUN_020876f4 - readable. matched: src/arm9/FUN_020876f4.c
/* Free each non-null save buffer pool in the 4-slot table and clear its entry. */
#include <psz_save.h>

extern void *g_SaveBufSlots[SAVE_BUF_SLOT_COUNT];

void SaveBufMgr_FreeSlots(void)
{
    void **slot_table = g_SaveBufSlots;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < SAVE_BUF_SLOT_COUNT; slot_idx++)
        if (slot_table[slot_idx]) {
            SaveBuf_FreePool(slot_table[slot_idx]);
            slot_table[slot_idx] = 0;
        }
}

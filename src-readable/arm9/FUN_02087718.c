// FUN_02087718 - readable. matched: src/arm9/FUN_02087718.c
/* Return the save buffer handle for slot_idx when slot_idx < 4, else null. */
#include <psz_save.h>

extern void *g_SaveBufSlotTable[SAVE_BUF_SLOT_COUNT];

void *SaveBufMgr_GetSlot(s32 slot_idx)
{
    void *slot_handle = 0;

    if (slot_idx < SAVE_BUF_SLOT_COUNT)
        slot_handle = g_SaveBufSlotTable[slot_idx];
    return slot_handle;
}

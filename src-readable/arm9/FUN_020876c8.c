// FUN_020876c8 - readable. matched: src/arm9/FUN_020876c8.c
/* Free any existing save buffer slots and allocate four fresh 2048-byte buffer pools. */
#include <psz_save.h>

extern void *g_SaveBufHandles[SAVE_BUF_SLOT_COUNT];

void SaveBufMgr_AllocSlots(void)
{
    s32 slot_idx;

    SaveBufMgr_FreeSlots();
    for (slot_idx = 0; slot_idx < SAVE_BUF_SLOT_COUNT; slot_idx++)
        g_SaveBufHandles[slot_idx] = SaveBuf_AllocPool(SAVE_BUF_SLOT_BYTES, 0, 0);
}

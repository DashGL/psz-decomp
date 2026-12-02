// FUN_0208703c - readable. matched: src/arm9/FUN_0208703c.c
/* Copy the active character save into an aligned bounce buffer and start an async flash write. */
#include <psz_gameplay_v5.h>

s32 SaveMgr_SaveCharacterSlot(SaveManager *mgr, s32 base_slot)
{
    s32 char_slot = mgr->active_slot;

    if (char_slot >= 0 && char_slot < SAVE_CHAR_SLOT_COUNT && FlashSave_IsReady()) {
        void *bounce_buf;

        char_slot = mgr->active_slot;
        CharSave_UpdateTimestamp(&mgr->char_save.timestamp);
        SaveMgr_PrepareWrite(mgr);
        bounce_buf = mgr->flash_buf;
        if (bounce_buf) {
            psz_delete_array(bounce_buf);
            mgr->flash_buf = 0;
        }
        mgr->flash_buf = psz_new_aligned(SAVE_CHAR_DATA_SIZE, SAVE_BUF_ALIGN);
        bounce_buf = mgr->flash_buf;
        if (bounce_buf) {
            MI_CpuCopyFast(&mgr->char_save, bounce_buf, SAVE_CHAR_DATA_SIZE);
            if (FlashSave_WriteSlot(base_slot + char_slot, mgr->flash_buf, 0))
                return 1;
            bounce_buf = mgr->flash_buf;
            if (bounce_buf) {
                psz_delete_array(bounce_buf);
                mgr->flash_buf = 0;
            }
        }
    }
    return 0;
}

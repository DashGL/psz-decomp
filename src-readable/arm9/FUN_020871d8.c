// FUN_020871d8 - readable. matched: src/arm9/FUN_020871d8.c
/* Copy the system save block into an aligned bounce buffer and start an async flash write. */
#include <psz_gameplay_v5.h>

s32 SaveMgr_SaveSystemData(SaveManager *mgr, s32 flash_slot)
{
    if (FlashSave_IsReady()) {
        if (mgr->flash_buf) {
            psz_delete_array(mgr->flash_buf);
            mgr->flash_buf = 0;
        }
        mgr->flash_buf = psz_new_aligned(SAVE_SYS_DATA_SIZE, SAVE_BUF_ALIGN);
        if (mgr->flash_buf) {
            MI_CpuCopyFast(mgr->sys_save, mgr->flash_buf, SAVE_SYS_DATA_SIZE);
            if (FlashSave_WriteSlot(flash_slot, mgr->flash_buf, 0))
                return 1;
            if (mgr->flash_buf) {
                psz_delete_array(mgr->flash_buf);
                mgr->flash_buf = 0;
            }
            return 0;
        }
    }
    return 0;
}

// FUN_02087150 - readable. matched: src/arm9/FUN_02087150.c
/* Load the system save block from flash slot 2, falling back to slot 3 or initializing defaults. */
#include <psz_gameplay_v5.h>

s32 SaveMgr_LoadSystemData(SaveManager *mgr)
{
    if (!mgr->busy_flag && FlashSave_IsReady()) {
        if (!FlashSave_ReadSlot(SAVE_SYS_PRIMARY_SLOT, mgr->sys_save)) {
            if (FlashSave_GetLastError() != SAVE_FLASH_ERR_CORRUPT ||
                !FlashSave_ReadSlot(SAVE_SYS_BACKUP_SLOT, mgr->sys_save)) {
                GP5_FILL_FAST_ZERO(mgr->sys_save, SAVE_SYS_DATA_SIZE);
                SysSave_ResetDefaults(mgr->sys_save);
            }
        }
        return 1;
    }
    return 0;
}

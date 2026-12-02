// FUN_02086e48 - readable. matched: src/arm9/FUN_02086e48.c
/* Load character save slot 0..2 from flash, falling back to its backup slot or resetting defaults. */
#include <psz_gameplay_v5.h>

s32 SaveMgr_LoadCharacterSlot(SaveManager *mgr, s32 char_slot)
{
    if (char_slot >= 0 && char_slot < SAVE_CHAR_SLOT_COUNT && !mgr->busy_flag && FlashSave_IsReady()) {
        if (FlashSave_ReadSlot(char_slot + SAVE_CHAR_SLOT_BASE, &mgr->char_save)) {
            mgr->active_slot = char_slot;
            SaveMgr_RefreshHud();
            SaveMgr_OnSlotLoaded(mgr, GP5_AS_SAVE_HDR_VIEW(mgr)->slot_tag);
        } else if (FlashSave_GetLastError() == SAVE_FLASH_ERR_CORRUPT &&
                   FlashSave_ReadSlot(char_slot + SAVE_CHAR_BACKUP_BASE, &mgr->char_save)) {
            mgr->active_slot = char_slot;
            SaveMgr_RefreshHud();
            SaveMgr_OnSlotLoaded(mgr, GP5_AS_SAVE_HDR_VIEW(mgr)->slot_tag);
        } else {
            GP5_FILL_FAST_ZERO(&mgr->char_save, SAVE_CHAR_DATA_SIZE);
            CharSave_ResetProfile(&mgr->char_save);
            mgr->active_slot = char_slot;
        }
        return 1;
    }
    return 0;
}

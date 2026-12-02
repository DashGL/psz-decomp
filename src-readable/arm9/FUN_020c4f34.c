// FUN_020c4f34 - readable. matched: src/arm9/FUN_020c4f34.c
/* Verify backup card readiness (type 1 or 2); on failure set SaveTask error 104 and return 0. */
#include <psz_engine_ext.h>

s32 SaveTask_CheckBackupReady(SaveTaskExt *task)
{
    if (EXT_FLAG_BIT(EXT_TO_U8(CARD_GetBackupType()) == SAVETASK_BACKUP_READY_A) != 1
        && EXT_FLAG_BIT(EXT_TO_U8(CARD_GetBackupType()) == SAVETASK_BACKUP_READY_B) != 1) {
        task->error_code = SAVETASK_ERR_NOT_READY;
        return 0;
    }
    return 1;
}

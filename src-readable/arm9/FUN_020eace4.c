// FUN_020eace4 - readable. matched: src/arm9/FUN_020eace4.c
/* Rotate backup NVRAM user ID into primary slot, reload backup, and persist. */
#include "psz_upper_v6.h"

s32 DwcNvram_RotateAndSaveUserId(DwcNvramUserId *user_id, void *work_buf)
{
    DwcNvramUserId current_id;
    DwcNvram_UnpackUserId(&current_id, work_buf);
    user_id->primary_id = user_id->backup_id;
    user_id->backup_id = current_id.backup_id;
    if (DwcNvram_WriteUserIdBlocks(user_id, work_buf))
        return 1;
    return 0;
}

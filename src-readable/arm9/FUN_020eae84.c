// FUN_020eae84 - readable. matched: src/arm9/FUN_020eae84.c
/* Check whether both unpacked NVRAM user ID halves are zero. */
#include "psz_upper_v6.h"

u32 DwcNvram_IsUserIdEmpty(void)
{
    DwcNvramUserId user_id;
    DwcNvram_UnpackUserId(&user_id);
    if (user_id.backup_id == 0 && user_id.primary_id == 0)
        return 1;
    return 0;
}

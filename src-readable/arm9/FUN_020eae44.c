// FUN_020eae44 - readable. matched: src/arm9/FUN_020eae44.c
/* Unpack the NVRAM user ID into the caller buffer and set its validity flag. */
#include "psz_upper_v6.h"

u32 DwcNvram_LoadUserId(DwcNvramUserId *out_id)
{
    DwcNvramUserId unpacked;
    DwcNvram_UnpackUserId(&unpacked);
    out_id->primary_id = unpacked.primary_id;
    out_id->backup_id = unpacked.backup_id;
    if (unpacked.primary_id == 0) {
        out_id->valid = 0;
        return 0;
    }
    out_id->valid = 1;
    return 1;
}

// FUN_020dd2fc - readable. matched: src/arm9/FUN_020dd2fc.c
/* Set the dirty bit (bit 2) on a DWC account record if its type is a GameSpy profile ID. */
#include "psz_upper_v3.h"

void DwcAcc_MarkGsProfileDirty(DwcAccFriendData *record)
{
    if (DwcAcc_GetFriendType(record) == DWC_ACC_TYPE_GS_PROFILE) {
        u32 updated_flags = DwcAcc_GetFlags(record) | DWC_ACC_FLAG_DIRTY;
        DwcAcc_SetFlags(record, updated_flags);
    }
}

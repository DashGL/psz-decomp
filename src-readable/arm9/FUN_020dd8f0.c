// FUN_020dd8f0 - readable. matched: src/arm9/FUN_020dd8f0.c
/* Zero a DWC friend record, store a GameSpy profile ID, and tag it as profile-ID type (3). */
#include "psz_upper_v3.h"

void DwcAcc_SetGsProfileData(DwcAccFriendData *record, u32 profile_id)
{
    Upper_MiCpuFill8(record, 0, DWC_ACC_FRIEND_DATA_SIZE);
    DwcAcc_SetDataLow(record, profile_id);
    DwcAcc_SetFriendType(record, DWC_ACC_TYPE_GS_PROFILE);
}

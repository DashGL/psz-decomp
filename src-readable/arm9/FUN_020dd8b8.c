// FUN_020dd8b8 - readable. matched: src/arm9/FUN_020dd8b8.c
/* Export a user's own friend data using either their GameSpy profile ID or pseudo login ID. */
#include "psz_upper_v5.h"

void DwcAcc_ExportFriendData(const DwcAccUserData *user_data, DwcAccFriendData *out_friend)
{
    Upper5_MiCpuFill8(out_friend, 0, DWC_ACC_FRIEND_DATA_BYTES);
    if (DwcAcc_HasAuthenticId(user_data)) {
        DwcAcc_SetDataLow(out_friend, user_data->gs_profile_id);
        DwcAcc_SetFriendType(out_friend, DWC_ACC_FRIEND_TYPE_GS);
        return;
    }
    *out_friend = user_data->pseudo_id;
}

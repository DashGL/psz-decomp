// FUN_020dd788 - readable. matched: src/arm9/FUN_020dd788.c
/* Store authentic login ID and GameSpy profile ID into user data, recompute CRC, and mark dirty. */
#include "psz_upper_v5.h"

u32 DwcAcc_CommitUserData(DwcAccUserData *user_data, const DwcAccLoginId *authentic_id, u32 gs_profile_id)
{
    u32 crc_table[256];
    user_data->authentic_id = *authentic_id;
    user_data->gs_profile_id = gs_profile_id;
    Upper5_Crc32InitTable(crc_table, DWC_ACC_CRC32_POLY);
    user_data->crc32 = Upper5_Crc32Calc(crc_table, user_data, DWC_ACC_USERDATA_CRC_LEN);
    return user_data->flag |= DWC_ACC_USERDATA_FLAG_DIRTY;
}

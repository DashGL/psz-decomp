// FUN_020dd6e8 - readable. matched: src/arm9/FUN_020dd6e8.c
/* Return 1 if the stored CRC-32 at offset 0x3c matches the computed DWC user data CRC. */
#include "psz_upper_v5.h"

s32 DwcAcc_VerifyUserDataCrc(const DwcAccUserData *user_data)
{
    u32 crc_table[256];
    u32 computed_crc;
    Upper5_Crc32InitTable(crc_table, DWC_ACC_CRC32_POLY);
    computed_crc = Upper5_Crc32Calc(crc_table, user_data, DWC_ACC_USERDATA_CRC_LEN);
    if (computed_crc != user_data->crc32)
        return 0;
    return 1;
}

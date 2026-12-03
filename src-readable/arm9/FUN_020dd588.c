// FUN_020dd588 - readable. matched: src/arm9/FUN_020dd588.c
/* Initialize a 64-byte DWC user-data record with a fresh pseudo ID, CRC32 checksum, and dirty flag. */
#include "psz_upper_v8.h"

void DwcAcc_CreateUserData(DwcAccUserData *user_data, s32 gamecode)
{
    u8 crc_table[DWC_ACC_CRC32_TABLE_BYTES];
    Upper8_MiCpuFill8(user_data, 0, DWC_ACC_USERDATA_SIZE);
    user_data->size = DWC_ACC_USERDATA_SIZE;
    user_data->gs_profile_id = 0;
    user_data->gamecode = gamecode;
    DwcAcc_GeneratePseudoId(&user_data->pseudo_id);
    DwcAcc_ClearLoginId(&user_data->authentic_id, 0);
    Upper8_Crc32InitTable(crc_table, DWC_ACC_CRC32_POLY);
    user_data->crc32 = Upper8_Crc32Calc(crc_table, user_data, DWC_ACC_USERDATA_CRC_LEN);
    user_data->flag |= 1;
}

// FUN_020e9f4c - readable. matched: src/arm9/FUN_020e9f4c.c
/* Pack the user ID, compute CRC-16, and update both redundant NVRAM config copies. */
#include "psz_upper_v6.h"

s32 DwcNvram_WriteUserIdBlocks(void *user_id, void *work_ptr)
{
    DwcNvramUserIdWork *work = work_ptr;
    s32 nvram_offset = g_DwcNvramState.config_offset;
    s32 copy_idx;
    DwcNvram_PackUserId(user_id);
    Upper6_Crc16_InitTable(work->crc_table, DWC_NVRAM_CRC_POLY);
    for (copy_idx = 0; copy_idx < DWC_NVRAM_USERID_COPIES; copy_idx++, nvram_offset += DWC_NVRAM_BLOCK_SIZE) {
        if (DwcNvram_ReadBlock(nvram_offset, DWC_NVRAM_BLOCK_SIZE, &work->block) == 0) {
            Upper6_OsPanicReset();
            return 0;
        }
        MI_CpuCopy8(g_DwcNvramPackedBuf, work->block.user_id_packed, DWC_NVRAM_USERID_PACKED_LEN);
        work->block.crc16 = Upper6_Crc16_Calc(work->crc_table, &work->block, DWC_NVRAM_CRC_DATA_LEN);
        do
            DwcNvram_WriteBlock(nvram_offset, DWC_NVRAM_BLOCK_SIZE, &work->block);
        while (Upper6_DwcNvram_VerifyBlock(&work->block, nvram_offset, DWC_NVRAM_BLOCK_SIZE, work->verify_buf) == 0);
    }
    if (DwcNvram_CommitWrite())
        return 1;
    return 0;
}

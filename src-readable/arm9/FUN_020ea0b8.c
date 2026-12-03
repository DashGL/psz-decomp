// FUN_020ea0b8 - readable. matched: src/arm9/FUN_020ea0b8.c
/* Compute CRC-16 for all four 256-byte NVRAM blocks, write with verify, and commit. */
#include "psz_upper_v6.h"

s32 DwcNvram_WriteAllBlocksWithCrc(DwcNvramWriteWork *work)
{
    s32 nvram_offset = g_DwcNvramState.config_offset;
    DwcNvramApSlot *slot = work->blocks;
    s32 block_idx;
    for (block_idx = 0; block_idx < DWC_NVRAM_BLOCK_COUNT; slot++, block_idx++, nvram_offset += DWC_NVRAM_BLOCK_SIZE) {
        slot->crc16 = Upper6_Crc16_Calc(work->crc_table, slot, DWC_NVRAM_CRC_DATA_LEN);
        do
            DwcNvram_WriteBlock(nvram_offset, DWC_NVRAM_BLOCK_SIZE, slot);
        while (Upper6_DwcNvram_VerifyBlock(slot, nvram_offset, DWC_NVRAM_BLOCK_SIZE, work->verify_buf) == 0);
    }
    if (DwcNvram_CommitWrite())
        return 1;
    return 0;
}

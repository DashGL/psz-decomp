// FUN_020ea048 - readable. matched: src/arm9/FUN_020ea048.c
/* Write and verify each dirty 256-byte NVRAM configuration block, then commit. */
#include "psz_upper_v6.h"

s32 DwcNvram_WriteModifiedBlocks(DwcNvramApSlot *blocks, const s32 *dirty_flags, void *verify_buf)
{
    s32 nvram_offset = g_DwcNvramState.config_offset;
    s32 block_idx = 0;
    for (; block_idx < DWC_NVRAM_BLOCK_COUNT; dirty_flags++, blocks++, block_idx++, nvram_offset += DWC_NVRAM_BLOCK_SIZE) {
        if (*dirty_flags) {
            do
                DwcNvram_WriteBlock(nvram_offset, DWC_NVRAM_BLOCK_SIZE, blocks);
            while (Upper6_DwcNvram_VerifyBlock(blocks, nvram_offset, DWC_NVRAM_BLOCK_SIZE, verify_buf) == 0);
        }
    }
    if (DwcNvram_CommitWrite())
        return 1;
    return 0;
}

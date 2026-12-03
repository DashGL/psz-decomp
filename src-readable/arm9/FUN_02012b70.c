// FUN_02012b70 - readable. matched: src/arm9/FUN_02012b70.c
/* Search a NitroSystem G2D binary file header for the data block matching the requested FourCC signature. */
#include "psz_sdk_arm_v4.h"

NnsV4G2dBinaryBlockHeader *NNS_G2dFindBinaryBlock(NnsV4G2dBinaryFileHeader *file_hdr, s32 block_sig)
{
    NnsV4G2dBinaryBlockHeader *block = SDK_V4_ADD_BYTES(file_hdr, file_hdr->header_size);
    u16 num_blocks = file_hdr->data_blocks;
    u16 blk_idx = 0;

    for (; blk_idx < num_blocks; blk_idx++) {
        if (block->kind == block_sig)
            return block;
        block = SDK_V4_ADD_BYTES(block, block->size);
    }
    return 0;
}

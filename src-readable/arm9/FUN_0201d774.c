// FUN_0201d774 - readable. matched: src/arm9/FUN_0201d774.c
/* Locate the texture resource block inside a standalone BTX0 or combined NSBMD binary file. */
#include <psz_sdk_arm_v2.h>

void *NNS_G3dGetTex(NnsV2G3dResFileHeader *file_hdr)
{
    u32 *block_offsets = NNS_V2_BLOCK_OFFSET_TABLE(file_hdr);

    if (file_hdr->data_blocks == 1) {
        if (file_hdr->signature == NNS_G3D_SIG_BTX0)
            return NNS_V2_ADD_BYTES(file_hdr, block_offsets[0]);
        return 0;
    }
    return NNS_V2_ADD_BYTES(file_hdr, block_offsets[1]);
}

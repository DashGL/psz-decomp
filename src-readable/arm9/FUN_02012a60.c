// FUN_02012a60 - readable. matched: src/arm9/FUN_02012a60.c
/* Locate the CPOS character position info block in a G2D binary and output its payload pointer. */
#include <psz_sdk_arm.h>

u32 NNS_G2dGetUnpackedCharacterPosInfo(void *ncgr_file, void **out_pos_info)
{
    NnsG2dBinaryBlockHeader *block = NNS_G2dFindBinaryBlock(ncgr_file, NNS_G2D_SIG_CPOS);

    if (block) {
        *out_pos_info = block->payload;
        return 1;
    }
    *out_pos_info = 0;
    return 0;
}

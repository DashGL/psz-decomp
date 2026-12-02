// FUN_020129d8 - readable. matched: src/arm9/FUN_020129d8.c
/* Locate the CHAR character block in an NCGR binary, unpack its pixel pointer, and output it. */
#include <psz_sdk_arm.h>

u32 NNS_G2dGetUnpackedCharacterData(void *ncgr_file, void **out_char_data)
{
    NnsG2dBinaryBlockHeader *block = NNS_G2dFindBinaryBlock(ncgr_file, NNS_G2D_SIG_CHAR);

    if (!block) {
        *out_char_data = 0;
        return 0;
    }
    NNS_G2dUnpackCharacterData(SDK_ARM_PTR(block->payload));
    *out_char_data = block->payload;
    return 1;
}

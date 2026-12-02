// FUN_02012a24 - readable. matched: src/arm9/FUN_02012a24.c
/* Locate the CHAR block in a BG character binary, unpack its pixel pointer, and output it. */
#include <psz_sdk_arm.h>

u32 NNS_G2dGetUnpackedBGCharacterData(void *ncbr_file, void **out_char_data)
{
    NnsG2dBinaryBlockHeader *block = NNS_G2dFindBinaryBlock(ncbr_file, NNS_G2D_SIG_CHAR);

    if (!block) {
        *out_char_data = 0;
        return 0;
    }
    NNS_G2dUnpackBGCharacterData(SDK_ARM_PTR(block->payload));
    *out_char_data = block->payload;
    return 1;
}

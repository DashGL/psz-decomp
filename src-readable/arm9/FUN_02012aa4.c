// FUN_02012aa4 - readable. matched: src/arm9/FUN_02012aa4.c
/* Locate the PLTT palette block in an NCLR binary, unpack its data pointer, and output it. */
#include <psz_sdk_arm.h>

u32 NNS_G2dGetUnpackedPaletteData(void *nclr_file, void **out_pltt_data)
{
    NnsG2dBinaryBlockHeader *block = NNS_G2dFindBinaryBlock(nclr_file, NNS_G2D_SIG_PLTT);

    if (!block) {
        *out_pltt_data = 0;
        return 0;
    }
    NNS_G2dUnpackPaletteData(SDK_ARM_PTR(block->payload));
    *out_pltt_data = block->payload;
    return 1;
}

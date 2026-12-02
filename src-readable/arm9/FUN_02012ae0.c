// FUN_02012ae0 - readable. matched: src/arm9/FUN_02012ae0.c
/* Locate the PCMP palette compression info block in an NCLR binary, unpack it, and output it. */
#include <psz_sdk_arm.h>

u32 NNS_G2dGetUnpackedPaletteCompInfo(void *nclr_file, void **out_comp_info)
{
    NnsG2dBinaryBlockHeader *block = NNS_G2dFindBinaryBlock(nclr_file, NNS_G2D_SIG_PCMP);

    if (!block) {
        *out_comp_info = 0;
        return 0;
    }
    NNS_G2dUnpackPaletteCompInfo(SDK_ARM_PTR(block->payload));
    *out_comp_info = block->payload;
    return 1;
}

// FUN_020128d8 - readable. matched: src/arm9/FUN_020128d8.c
/* Locate the CEBK cell-bank block in an NCER binary, unpack it in place, and output its payload. */
#include <psz_sdk_arm.h>

u32 NNS_G2dGetUnpackedCellBank(void *ncer_file, void **out_cell_bank)
{
    NnsG2dBinaryBlockHeader *block = NNS_G2dFindBinaryBlock(ncer_file, NNS_G2D_SIG_CEBK);

    if (!block) {
        *out_cell_bank = 0;
        return 0;
    }
    NNS_G2dUnpackNCE(block->payload);
    *out_cell_bank = block->payload;
    return 1;
}

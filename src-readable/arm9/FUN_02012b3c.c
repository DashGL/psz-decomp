// FUN_02012b3c - readable. matched: src/arm9/FUN_02012b3c.c
/* Locate the SCRN screen-data block in an NSCR binary and output its payload pointer. */
#include <psz_sdk_arm.h>

u32 NNS_G2dGetUnpackedScreenData(void *nscr_file, void **out_scrn_data)
{
    NnsG2dBinaryBlockHeader *block = NNS_G2dFindBinaryBlock(nscr_file, NNS_G2D_SIG_SCRN);

    if (block) {
        *out_scrn_data = block->payload;
        return 1;
    }
    *out_scrn_data = 0;
    return 0;
}

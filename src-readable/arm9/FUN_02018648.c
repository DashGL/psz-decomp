// FUN_02018648 - readable. matched: src/arm9/FUN_02018648.c
/* Validate an NFTR font binary, unpack its internal pointers, locate the FINF block, and normalize v1.00. */
#include "psz_sdk_arm_v4.h"

BOOL NNS_G2dGetUnpackedFont(NnsV4G2dBinaryFileHeader *nftr_hdr, u8 **out_font)
{
    BOOL is_old_ver = 0;
    NnsV4G2dBinaryBlockHeader *finf_blk;

    if (!NNSi_V4G2dIsBinFileValid(nftr_hdr, NNS_V4_G2D_SIG_NFTR, NNS_V4_G2D_NFTR_VER_1_1)) {
        if (!NNSi_V4G2dIsBinFileValid(nftr_hdr, NNS_V4_G2D_SIG_NFTR, NNS_V4_G2D_NFTR_VER_1_0))
            NITRO_V4_OsTerminate();
        is_old_ver = 1;
    }

    NNS_V4_G2dFontUnpackPtrs(nftr_hdr);

    finf_blk = NNS_G2dFindBinaryBlock(nftr_hdr, NNS_V4_G2D_SIG_FINF);
    if (!finf_blk) {
        *out_font = 0;
        return 0;
    }

    *out_font = SDK_V4_ADD_BYTES(finf_blk, 8);
    if (is_old_ver) {
        NnsV4G2dFontRes *font_res = SDK_V4_PTR(*out_font);
        font_res->cglp->rotate_mode = 0;
    }
    return 1;
}

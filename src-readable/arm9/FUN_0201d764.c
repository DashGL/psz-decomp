// FUN_0201d764 - readable. matched: src/arm9/FUN_0201d764.c
/* Resolve the first block pointer (model set) from an NNS_G3d binary file header. */
#include "psz_sdk_arm_v4.h"

void *NNS_G3dGetMdlSet(void *res_file)
{
    NnsV4G3dResFileHeader *hdr = res_file;
    u16 blk_tbl_ofs = hdr->header_size;
    s32 blk_ofs = *SDK_V4_U32_PTR(SDK_V4_ADD_BYTES(res_file, blk_tbl_ofs));

    return SDK_V4_ADD_BYTES(res_file, blk_ofs);
}

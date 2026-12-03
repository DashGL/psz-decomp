// FUN_0201879c - readable. matched: src/arm9/FUN_0201879c.c
/* Relocate file-relative offsets to runtime memory pointers across all blocks of an NFTR font binary. */
#include <psz_sdk_arm_v3.h>

void NNSi_G2dFontResolvePointers(NnsV3G2dNftrHeader *font_hdr)
{
    u32 base_addr = SDK_V3_U32(font_hdr);
    NnsV3G2dNftrBlock *block = NNS_V3_NFTR_FIRST_BLOCK(font_hdr);
    s32 idx;

    for (idx = 0; idx < font_hdr->data_blocks; idx++) {
        u32 offset;
        switch (block->kind) {
        case NNS_V3_G2D_SIG_FINF:
            block->cglp_or_cmap_next += base_addr;
            offset = block->finf_cwdh;
            if (offset)
                block->finf_cwdh = offset + base_addr;
            offset = block->finf_cmap;
            if (offset)
                block->finf_cmap = offset + base_addr;
            break;
        case NNS_V3_G2D_SIG_CWDH:
            offset = block->cwdh_next;
            if (offset)
                block->cwdh_next = offset + base_addr;
            break;
        case NNS_V3_G2D_SIG_CMAP:
            offset = block->cglp_or_cmap_next;
            if (offset)
                block->cglp_or_cmap_next = offset + base_addr;
            break;
        case NNS_V3_G2D_SIG_CGLP:
            break;
        }
        block = NNS_V3_NFTR_NEXT_BLOCK(block);
    }
}

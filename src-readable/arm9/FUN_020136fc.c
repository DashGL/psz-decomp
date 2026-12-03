// FUN_020136fc - readable. matched: src/arm9/FUN_020136fc.c
/* Flush DCache, upload palette data to Main/Sub OBJ or 3D Texture palette VRAM, and update the palette proxy. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dLoadPaletteEx(NnsV4G2dPlttLoadInfo *pltt_info, u32 vram_ofs, s32 vram_type, u32 *pltt_proxy)
{
    void *raw_data = pltt_info->raw_data;
    u32 byte_size = pltt_info->byte_size;

    NITRO_V4_DcFlushRangeU32(raw_data, byte_size);
    switch (vram_type) {
    case 1:
        if (pltt_info->b_extended) {
            NITRO_V4_GxBeginLoadObjExtPltt();
            NITRO_V4_GxLoadObjExtPltt(raw_data, vram_ofs, byte_size);
            NITRO_V4_GxEndLoadObjExtPltt();
        } else
            NITRO_V4_GxLoadObjPltt(raw_data, vram_ofs, byte_size);
        break;
    case 2:
        if (pltt_info->b_extended) {
            NITRO_V4_GxBeginLoadSubExtPltt();
            NITRO_V4_GxLoadSubExtPltt(raw_data, vram_ofs, byte_size);
            NITRO_V4_GxEndLoadSubExtPltt();
        } else
            NITRO_V4_GxLoadSubObjPltt(raw_data, vram_ofs, byte_size);
        break;
    case 0:
        NITRO_V4_GxBeginLoadPltt();
        NITRO_V4_GxLoadPltt(raw_data, vram_ofs, byte_size);
        NITRO_V4_GxEndLoadPltt();
        break;
    }
    pltt_proxy[0] = pltt_info->fmt;
    pltt_proxy[1] = pltt_info->b_extended;
    NNS_V4_G2dPlttProxySetBase(pltt_proxy, vram_type, vram_ofs);
}

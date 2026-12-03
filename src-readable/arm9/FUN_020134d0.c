// FUN_020134d0 - readable. matched: src/arm9/FUN_020134d0.c
/* Upload 1D-mapped character image data to 3D texture or main/sub OBJ VRAM and populate its image proxy. */
#include "psz_arm_tail_v1.h"

void NNS_G2dLoadImage1DMapping(At1G2dCharData *char_data, u32 vram_offset, int vram_type, u32 *img_proxy)
{
    u32 mapping_flags = char_data->maping_type;
    u32 dimension;

    switch (vram_type) {
    case 0:
        break;
    case 1:
        AT1_REG_DISPCNT = (AT1_REG_DISPCNT & 0xffcfffefu) | mapping_flags;
        break;
    case 2:
        AT1_REG_DB_DISPCNT = (AT1_REG_DB_DISPCNT & 0xffcfffefu) | mapping_flags;
        break;
    }
    AT1_DC_FlushRange(char_data->raw_data, char_data->byte_size);
    switch (vram_type) {
    case 0:
        GX_BeginLoadTex();
        GX_LoadTex(AT1_CHAR_PTR(char_data->raw_data), vram_offset, char_data->byte_size);
        GX_EndLoadTex();
        break;
    case 1:
        GX_LoadOBJ(char_data->raw_data, vram_offset, char_data->byte_size);
        break;
    case 2:
        GXS_LoadOBJ(char_data->raw_data, vram_offset, char_data->byte_size);
        break;
    }
    if (!char_data->maping_type) {
        switch (char_data->width_tiles) {
        case 1: dimension = 0; break;
        case 2: dimension = 1; break;
        case 4: dimension = 2; break;
        case 8: dimension = 3; break;
        case 16: dimension = 4; break;
        case 32: dimension = 5; break;
        default: dimension = 0; break;
        }
        img_proxy[3] = dimension;
        switch (char_data->height_tiles) {
        case 1: dimension = 0; break;
        case 2: dimension = 1; break;
        case 4: dimension = 2; break;
        case 8: dimension = 3; break;
        case 16: dimension = 4; break;
        case 32: dimension = 5; break;
        default: dimension = 0; break;
        }
        img_proxy[4] = dimension;
    } else {
        img_proxy[3] = char_data->width_tiles;
        img_proxy[4] = char_data->height_tiles;
    }
    img_proxy[5] = char_data->pixel_fmt;
    img_proxy[6] = 0;
    img_proxy[7] = 1;
    img_proxy[8] = char_data->maping_type;
    NNS_G2dImgProxySetLocation(img_proxy, vram_type, vram_offset);
}

// FUN_02015768 - readable. matched: src/arm9/FUN_02015768.c
/* Resolve a BG layer's VRAM screen base, clamp dimensions, flush cache, and copy screen tile data. */
#include <psz_sdk_arm_v3.h>

void NNS_G2dBGLoadScreenRect(s32 bg_id, NnsV3G2dScreenData *scr_data)
{
    s32 bg_w, bg_h;
    s32 scr_base_idx, vram_base, vram_ptr;
    s32 copy_w, copy_h;

    scr_base_idx = (NNS_V3_G2D_READ_BGCNT(bg_id) & NNS_V3_G2D_BGCNT_SCR_BASE_MASK) >> NNS_V3_G2D_BGCNT_SCR_BASE_SHIFT;
    if (bg_id > NNS_V3_G2D_BG_MAIN_MAX)
        vram_base = NNS_V3_G2D_VRAM_SUB_BG_BASE;
    else
        vram_base = NNS_V3_G2D_VRAM_MAIN_BG_BASE + NNS_V3_G2D_MAIN_BG_SCR_OFFSET();
    vram_ptr = vram_base + (scr_base_idx << NNS_V3_G2D_SCR_BLOCK_SHIFT);
    copy_w = SDK_V3_U32(scr_data->pixel_width) >> NNS_V3_G2D_TILE_PIXELS_SHIFT;
    copy_h = SDK_V3_U32(scr_data->pixel_height) >> NNS_V3_G2D_TILE_PIXELS_SHIFT;
    NNSi_G2dBGGetScreenSize(&bg_w, &bg_h, bg_id);
    if (bg_w <= copy_w)
        copy_w = bg_w;
    if (bg_h <= copy_h)
        copy_h = bg_h;
    DC_FlushRange(&scr_data->raw_data, SDK_V3_U32(scr_data->data_size));
    NNSi_G2dBGCopyScreenRect(vram_ptr, scr_data, 0, 0, 0, 0, bg_w, bg_h, copy_w, copy_h);
}

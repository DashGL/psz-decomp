// FUN_02017e78 - readable. matched: src/arm9/FUN_02017e78.c
/* Fill a rectangular region of a 16-bit text BG screen map with sequential character tile indices. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dMapScrToCharText(u16 *scr_ptr, s32 area_w, s32 area_h, s32 scr_pitch, u32 base_tile, u32 pltt_idx)
{
    s32 col_idx;
    s32 row_idx;
    u16 pltt_bits = NNS_V2_U16(pltt_idx << NNS_G2D_SCR_PALETTE_SHIFT);

    for (row_idx = 0; row_idx < area_h; row_idx++) {
        u16 *dst_cell = scr_ptr;
        for (col_idx = 0; col_idx < area_w; col_idx++)
            *dst_cell++ = NNS_V2_U16((base_tile++) | pltt_bits);
        scr_ptr += scr_pitch;
    }
}

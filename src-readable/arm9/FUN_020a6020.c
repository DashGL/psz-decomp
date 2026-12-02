// FUN_020a6020 - readable. matched: src/arm9/FUN_020a6020.c
/* Pack Nintendo DS OAM attributes (position, mode, effect, shape, color, tile, palette, affine) into 6 bytes. */
#include <psz_ui_v6.h>

void G2Oam_PackAttrWords(G2OamAttrWords *oam_out, s32 pos_x, s32 pos_y, s32 obj_prio,
                         s32 obj_mode, s32 mosaic_en, s32 fx_mode, s32 obj_shape,
                         s32 color_mode, s32 tile_name, s32 pal_idx, s32 affine_idx)
{
    if (fx_mode == G2_OAM_EFFECT_AFFINE || fx_mode == G2_OAM_EFFECT_AFFINE_DBL) {
        if (obj_mode == G2_OAM_MODE_BITMAP)
            oam_out->attr01 = ((((UIV6_TO_U32(pos_x) & G2_OAM_X_MASK) << 16) |
                (obj_shape | ((mosaic_en << 12) | ((obj_mode << 10) | ((affine_idx << 25) | (pos_y & G2_OAM_Y_MASK)))))) |
                fx_mode);
        else
            oam_out->attr01 = ((((UIV6_TO_U32(pos_x) & G2_OAM_X_MASK) << 16) |
                (obj_shape | ((mosaic_en << 12) | ((obj_mode << 10) | (((affine_idx << 25) | (color_mode << 13)) | (pos_y & G2_OAM_Y_MASK)))))) |
                fx_mode);
    } else {
        if (obj_mode == G2_OAM_MODE_BITMAP)
            oam_out->attr01 = ((((UIV6_TO_U32(pos_x) & G2_OAM_X_MASK) << 16) |
                (obj_shape | ((mosaic_en << 12) | ((pos_y & G2_OAM_Y_MASK) | (obj_mode << 10))))) |
                fx_mode);
        else
            oam_out->attr01 = ((((UIV6_TO_U32(pos_x) & G2_OAM_X_MASK) << 16) |
                (obj_shape | ((mosaic_en << 12) | ((obj_mode << 10) | ((color_mode << 13) | (pos_y & G2_OAM_Y_MASK)))))) |
                fx_mode);
    }
    oam_out->attr2 = UIV6_TO_U16((pal_idx << 12) | (tile_name | (obj_prio << 10)));
}

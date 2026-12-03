// FUN_020a5424 - readable. matched: src/arm9/FUN_020a5424.c
/* Pack position, priority, mode, mosaic, effect, shape, color, and tile fields into a DS OAM attribute entry. */
#include <psz_ui_v7.h>

void G2_PackOamAttr(
    GXOamAttrPacked *oam,
    s32 pos_x,
    s32 pos_y,
    s32 prio,
    s32 obj_mode,
    s32 mosaic_en,
    s32 obj_effect,
    s32 obj_shape,
    s32 color_mode,
    s32 tile_idx,
    s32 pal_param,
    s32 affine_idx)
{
    if (obj_effect == OAM_EFFECT_AFFINE || obj_effect == OAM_EFFECT_AFFINE_DOUBLE) {
        if (obj_mode == OAM_MODE_BITMAP)
            oam->attr01 = UIV7_TO_U32(
                ((affine_idx << 25) | (pos_y & 0xff) | (obj_mode << 10)) |
                (mosaic_en << 12) | obj_shape | ((pos_x & 0x1ff) << 16) | obj_effect);
        else
            oam->attr01 = UIV7_TO_U32(
                ((affine_idx << 25) | (color_mode << 13) | (pos_y & 0xff) | (obj_mode << 10)) |
                (mosaic_en << 12) | obj_shape | ((pos_x & 0x1ff) << 16) | obj_effect);
    } else {
        if (obj_mode == OAM_MODE_BITMAP)
            oam->attr01 = UIV7_TO_U32(
                ((pos_y & 0xff) | (obj_mode << 10)) |
                (mosaic_en << 12) | obj_shape | ((pos_x & 0x1ff) << 16) | obj_effect);
        else
            oam->attr01 = UIV7_TO_U32(
                ((color_mode << 13) | (pos_y & 0xff) | (obj_mode << 10)) |
                (mosaic_en << 12) | obj_shape | ((pos_x & 0x1ff) << 16) | obj_effect);
    }
    oam->attr2 = UIV7_TO_U16((pal_param << 12) | (tile_idx | (prio << 10)));
}

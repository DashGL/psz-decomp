// FUN_020aebe0 - readable. matched: src/arm9/FUN_020aebe0.c
/* Construct a dual shop text box pair and configure both boxes from the supplied layout sources. */
#include <psz_ui_v3.h>

ShopDualTextBox *ShopDualTextBox_Ctor(ShopDualTextBox *dual, u8 *src_a, u8 *src_b, s32 base_offset)
{
    HudTextBox_Ctor(dual->primary_box);
    HudTextBox_Ctor(dual->secondary_box);
    dual->layout_src_a = src_a;
    dual->layout_src_b = src_b;
    dual->base_tile_offset = base_offset;
    dual->used_tile_offset = 0;
    ShopDualTextBox_ConfigBox(dual, dual->primary_box, dual->layout_src_a + 44, dual->layout_src_b + 4, SHOP_TEXT_BOX_PRIMARY_W, SHOP_TEXT_BOX_ROW_H);
    ShopDualTextBox_ConfigBox(dual, dual->secondary_box, dual->layout_src_a + 146, dual->layout_src_b + 16, SHOP_TEXT_BOX_SECONDARY_W, SHOP_TEXT_BOX_ROW_H);
    return dual;
}

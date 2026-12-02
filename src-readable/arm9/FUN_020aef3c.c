// FUN_020aef3c - readable. matched: src/arm9/FUN_020aef3c.c
/* Reset both shop dual-sprite text layers and draw descriptor text entries when provided. */
#include <psz_ui_v2.h>

void ShopDualSprite_BindDesc(ShopDualSprite *dual_sprite, ShopDualSpriteDesc *desc)
{
    TextLayer_SetVisible(&dual_sprite->primary, 0);
    TextLayer_SetVisible(&dual_sprite->secondary, 0);
    if (desc) {
        TextLayer_DrawWideStr(&dual_sprite->primary, desc->primary_text, 0, 0,
                              SHOP_TEXT_LAYER_MODE);
        TextLayer_DispatchStr(&dual_sprite->secondary, desc->secondary_text, 0, 0,
                              SHOP_TEXT_LAYER_MODE);
    }
}

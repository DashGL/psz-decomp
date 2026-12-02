// FUN_020af7bc - readable. matched: src/arm9/FUN_020af7bc.c
/* Construct variant B of a shop preview model controller with default icon index 1. */
#include <psz_ui_v2.h>

ShopPreviewModel *ShopPreviewModelB_Ctor(ShopPreviewModel *preview)
{
    TechEffectBase_Ctor(preview);
    preview->vtable = g_ShopPreviewModelBVtable;
    preview->state = 0;
    preview->icon_index = 1;
    preview->variant_mode = SHOP_PREVIEW_MODE_B;
    return preview;
}

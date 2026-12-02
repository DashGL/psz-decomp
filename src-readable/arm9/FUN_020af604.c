// FUN_020af604 - readable. matched: src/arm9/FUN_020af604.c
/* Construct variant A of a shop preview model controller with default icon index 1. */
#include <psz_ui_v2.h>

ShopPreviewModel *ShopPreviewModelA_Ctor(ShopPreviewModel *preview)
{
    TechEffectBase_Ctor(preview);
    preview->vtable = g_ShopPreviewModelAVtable;
    preview->state = 0;
    preview->icon_index = 1;
    preview->variant_mode = SHOP_PREVIEW_MODE_A;
    return preview;
}

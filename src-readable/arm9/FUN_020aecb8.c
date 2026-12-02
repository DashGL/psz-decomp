// FUN_020aecb8 - readable. matched: src/arm9/FUN_020aecb8.c
/* Hide, release buffers, and tear down both text layers of a shop dual-sprite widget. */
#include <psz_ui_v2.h>

ShopDualSprite *ShopDualSprite_Dtor(ShopDualSprite *dual_sprite)
{
    TextLayer_SetVisible(&dual_sprite->primary, 0);
    TextLayer_ReleaseBuffer(&dual_sprite->primary);
    TextLayer_SetVisible(&dual_sprite->secondary, 0);
    TextLayer_ReleaseBuffer(&dual_sprite->secondary);
    TextLayer_CleanupBase(&dual_sprite->secondary);
    TextLayer_CleanupBase(&dual_sprite->primary);
    return dual_sprite;
}

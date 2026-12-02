// FUN_020b3044 - readable. matched: src/arm9/FUN_020b3044.c
/* Enable sub-display BG layers and load the shared sprite handle for a sub-display sprite object. */
#include <psz_ui_v3.h>

SubDisplaySpriteObj *SubDisplaySprite_Ctor(SubDisplaySpriteObj *sprite)
{
    u32 sprite_id;

    sprite->sprite_handle = SUB_DISPLAY_SPRITE_SLOT_NONE;
    sprite->state = 0;
    SubDisplay_EnableBgLayers(SUB_DISPLAY_SPRITE_LAYER_MASK);
    sprite_id = g_SubDisplaySpriteId;
    sprite->sprite_handle = SpriteMgr_LoadHandle(SpriteMgr_GetInstance(), sprite_id, sprite_id, SUB_DISPLAY_SPRITE_LOAD_MODE);
    return sprite;
}

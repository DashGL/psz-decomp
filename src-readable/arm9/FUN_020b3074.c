// FUN_020b3074 - readable. matched: src/arm9/FUN_020b3074.c
/* Register sprite_obj with the global SpriteMgr instance and return sprite_obj. */
#include <psz_shop_ui.h>

void *SpriteMgr_AttachObject(void *sprite_obj)
{
    void *mgr = SpriteMgr_GetInstance();

    SpriteMgr_RegisterObj(mgr, sprite_obj);
    return sprite_obj;
}

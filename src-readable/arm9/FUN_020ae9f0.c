// FUN_020ae9f0 - readable. matched: src/arm9/FUN_020ae9f0.c
/* Construct a shop banner object, bind its vtable, and cache its owner tag word. */
#include <psz_ui_v2.h>

ShopBannerObj *ShopBannerObj_Ctor(ShopBannerObj *banner, void *spawn_desc)
{
    StageObjBase_Ctor(banner, spawn_desc, SHOP_BANNER_BASE_TYPE);
    banner->vtable = g_ShopBannerObjVtable;
    banner->cached_owner_tag = *banner->owner_tag_ptr;
    return banner;
}

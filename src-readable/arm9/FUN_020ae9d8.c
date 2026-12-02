// FUN_020ae9d8 - readable. matched: src/arm9/FUN_020ae9d8.c
/* Allocate and construct a shop banner stage object from its spawn descriptor. */
#include <psz_ui_v2.h>

ShopBannerObj *ShopBannerObj_Create(void *spawn_desc)
{
    ShopBannerObj *banner = psz_new(SHOP_BANNER_OBJ_BYTES);

    if (banner)
        banner = ShopBannerObj_Ctor(banner, spawn_desc);
    return banner;
}

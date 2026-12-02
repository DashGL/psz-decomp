// FUN_020aeb64 - readable. matched: src/arm9/FUN_020aeb64.c
/* Copy descriptor fields into panel, bind its animation handle if present, and enter state 0. */
#include <psz_shop_ui.h>

void ShopBanner_InitDescriptor(ShopBannerPanel *panel, const ShopBannerDesc *desc)
{
    panel->desc.param_a = desc->param_a;
    panel->desc.param_b = desc->param_b;
    panel->desc.param_c = desc->param_c;
    if (panel->anim_handle)
        BannerAnim_BindDesc(panel->anim_handle, &panel->desc);
    ShopBanner_SetState(panel, 0);
}

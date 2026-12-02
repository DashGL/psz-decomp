// FUN_020b3b4c - readable. matched: src/arm9/FUN_020b3b4c.c
/* Initialize a zone banner panel descriptor, reset state to 0, and apply if enabled. */
#include <psz_shop_ui.h>

void ZoneBanner_InitDescriptor(ZoneBannerPanel *panel, const ShopBannerDesc *desc, int enable_flag)
{
    panel->desc.param_a = desc->param_a;
    panel->desc.param_b = desc->param_b;
    panel->desc.param_c = desc->param_c;
    panel->enabled = enable_flag;
    if (panel->anim_handle)
        BannerAnim_BindDesc(panel->anim_handle, &panel->desc);
    ZoneBanner_SetState(panel, 0);
    if (panel->enabled)
        ZoneBanner_ApplyEnabled(panel);
}

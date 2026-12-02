// FUN_020aeb9c - readable. matched: src/arm9/FUN_020aeb9c.c
/* Transition a shop banner panel to its active state (state 1). */
#include <psz_shop_ui.h>

void ShopBanner_Activate(ShopBannerPanel *panel)
{
    ShopBanner_SetState(panel, 1);
}

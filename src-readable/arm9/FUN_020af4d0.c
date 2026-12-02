// FUN_020af4d0 - readable. matched: src/arm9/FUN_020af4d0.c
/* Configure a UI header banner's label descriptor from the static template and assign its default caption. */
#include <psz_ui_v5.h>

void UiHeaderBanner_SetupLabel(UiHeaderBanner *banner)
{
    UiBannerDescBlock desc = g_UiBannerDescTemplate;

    UiLabel_Configure(banner->label_ctrl, &desc);
    UiLabel_SetVisible(banner->label_ctrl, 0);
    UiLabel_SetText(banner->label_ctrl, g_UiBannerDefaultText, UI_BANNER_TEXT_X, 0, UI_BANNER_TEXT_ALIGN);
}

// FUN_020aeba8 - readable. matched: src/arm9/FUN_020aeba8.c
/* Transition a shop banner panel animation to next_state (0 or 1) and record the state. */
#include <psz_shop_ui.h>

void ShopBanner_SetState(ShopBannerPanel *panel, int next_state)
{
    if (next_state < SHOP_BANNER_STATE_LIMIT) {
        int prev_state = panel->state;
        const ShopBannerEntry *cur_entry = &g_ShopBannerStateEntries[next_state];
        const ShopBannerEntry *prev_entry =
            prev_state > 0 ? &g_ShopBannerStateEntries[prev_state]
                           : &g_ShopBannerDefaultEntries[0];
        void *handle = panel->anim_handle;

        if (handle)
            BannerAnim_Transition(handle, &panel->desc, prev_entry, cur_entry);
        panel->state = next_state;
    }
}

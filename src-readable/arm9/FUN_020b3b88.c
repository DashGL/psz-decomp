// FUN_020b3b88 - readable. matched: src/arm9/FUN_020b3b88.c
/* Transition a zone banner panel animation to next_state (< 1) and record the state. */
#include <psz_shop_ui.h>

void ZoneBanner_SetState(ZoneBannerPanel *panel, int next_state)
{
    if (next_state < ZONE_BANNER_STATE_LIMIT) {
        int prev_state = panel->state;
        const ShopBannerEntry *cur_entry = &g_ZoneBannerStateEntries[next_state];
        const ShopBannerEntry *prev_entry =
            prev_state > 0 ? &g_ZoneBannerStateEntries[prev_state]
                           : &g_ZoneBannerDefaultEntries[0];
        void *handle = panel->anim_handle;

        if (handle)
            BannerAnim_Transition(handle, &panel->desc, prev_entry, cur_entry);
        panel->state = next_state;
    }
}

// FUN_020a65c8 - readable. matched: src/arm9/FUN_020a65c8.c
/* Reset the three HUD chat panel status flag bytes in target store order. */
#include <psz_hud_sys.h>

void HudChatPanel_ClearFlags(void)
{
    HudChatPanelState *panel_state = &g_ChatPanelState;

    panel_state->flag_c = 0;
    panel_state->flag_a = 0;
    panel_state->flag_b = 0;
}

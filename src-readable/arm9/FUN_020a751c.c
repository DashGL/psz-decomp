// FUN_020a751c - readable. matched: src/arm9/FUN_020a751c.c
/* Reset the chat panel dirty flag and touch menu scroll state when no active panel blocks reset. */
#include <psz_ui_v3.h>

void ChatPanel_ResetIfReady(void)
{
    ChatLogPanelObj *panel = g_ChatPanelState.active_panel;

    if (!panel || panel->allow_reset) {
        TouchMenuCursorState *cursor_state;

        g_ChatPanelState.dirty_flag = 0;
        cursor_state = TouchMenuMgr_GetState();
        cursor_state->scroll_offset = 0;
        cursor_state->dirty_flag = 1;
    }
}

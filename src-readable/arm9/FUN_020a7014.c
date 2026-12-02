// FUN_020a7014 - readable. matched: src/arm9/FUN_020a7014.c
/* Execute the selected chat log panel menu action (confirm/callback, enter edit, or delete entry) with SFX. */
#include <psz_ui_v6.h>

void ChatLogPanel_ExecSelectedAction(ChatLogPanelObj *panel)
{
    switch (panel->selected_action) {
    case CHAT_LOG_ACT_SELECT:
        UiV6_PlayUiSfx(0, CHAT_LOG_SFX_CONFIRM, 0, 0, -1);
        g_ChatLogSelectionState[1] = panel->cursor_row - CHAT_LOG_BASE_SLOT_OFFSET + panel->list_ctrl->scroll_offset;
        UiV6_ChatLogApplySelection(panel, UiV6_ChatLogGetEntry(panel->list_ctrl, g_ChatLogSelectionState[1]));
        g_ChatLogSelectionState[0] = panel->list_ctrl->scroll_offset;
        if (panel->list_ctrl->has_confirm_cb)
            UiV6_ChatLogSetConfirmCb(panel, UiV6_ChatLogConfirmCallback);
        else
            UiV6_TouchMenuSubmitReq(panel, panel->panel_mode == 2 ? 4 : 7);
        break;
    case CHAT_LOG_ACT_EDIT:
        UiV6_PlayUiSfx(0, CHAT_LOG_SFX_CONFIRM, 0, 0, -1);
        panel->edit_state = 2;
        g_ChatLogSelectionState[1] = panel->cursor_row - CHAT_LOG_BASE_SLOT_OFFSET + panel->list_ctrl->scroll_offset;
        UiV6_ChatLogSetStatusText(panel, 1);
        panel->input_lock = 0;
        break;
    case CHAT_LOG_ACT_DELETE:
        UiV6_ChatLogDeleteEntry(panel, panel->cursor_row - CHAT_LOG_BASE_SLOT_OFFSET);
        UiV6_PlayUiSfx(0, CHAT_LOG_SFX_DELETE, 0, 0, -1);
        panel->input_lock = 1;
        break;
    }
}

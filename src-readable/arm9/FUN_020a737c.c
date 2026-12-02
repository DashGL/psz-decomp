// FUN_020a737c - readable. matched: src/arm9/FUN_020a737c.c
/* Schedule the confirm callback when a pending chat log entry exists, else cancel the menu. */
#include <psz_ui_v2.h>

void ChatLogPanel_HandleConfirm(ChatLogPanel *panel)
{
    ChatLogChildState *child_state = panel->child;

    if (child_state->pending_entry) {
        panel->anim_phase = 0;
        ChatLogPanel_ScheduleCallback(panel, UiV2_CallbackAddr(ChatLogPanel_OnConfirmReady));
    } else
        TouchMenuMgr_Cancel();
}

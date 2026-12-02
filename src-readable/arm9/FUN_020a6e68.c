// FUN_020a6e68 - readable. matched: src/arm9/FUN_020a6e68.c
/* Apply the selected chat history entry, play the confirm cue, and submit the panel confirm mode. */
#include <psz_ui_v3.h>

void ChatLogPanel_ApplyEntry(ChatLogPanelObj *panel)
{
    s32 row_idx = panel->selected_btn - CHAT_LOG_ROW_OFFSET;

    if (ChatHistoryRing_GetCount(TouchMenuMgr_GetState()) > row_idx) {
        void *entry = ChatHistoryRing_GetVisibleEntry(TouchMenuMgr_GetState(), row_idx);

        if (entry) {
            HudPaletteCache_Store(panel, entry);
            StageAudio_PlayCue(0, CHAT_LOG_CONFIRM_SFX_ID, 0, 0, -1);
            TouchMenu_SubmitRequest(panel, CHAT_LOG_CONFIRM_MODE);
        }
    }
}

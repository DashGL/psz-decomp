// FUN_020a73a0 - readable. matched: src/arm9/FUN_020a73a0.c
/* Clear the chat log status text box and render the selected message bank string when valid. */
#include <psz_ui_v3.h>

void ChatLogPanel_SetStatusText(ChatLogPanelObj *panel, s32 msg_idx)
{
    if (panel->status_text_box) {
        HudTextBox_Clear(panel->status_text_box, 0);
        if (msg_idx >= 0) {
            void *msg_mgr = MsgMgr_GetInstance();

            if (msg_mgr)
                TextLayer_DrawControlStr(panel->status_text_box, MsgMgr_GetEntry(msg_mgr, panel->status_msg_bank, 0, msg_idx), 0, 0, HUD_TEXT_ALIGN_CENTER);
        }
    }
}

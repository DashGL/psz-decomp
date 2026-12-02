// FUN_020a4b64 - readable. matched: src/arm9/FUN_020a4b64.c
/* Lazily allocate the PictoChat history ring during active gameplay and reset canvas and toolbar state. */
#include <psz_ui_v5.h>

void PictoChatSys_ResetSession(void)
{
    if (!g_PictoChatSys.history_mgr && GameStateManager_GetInstance()->curr_state == PICTOCHAT_GAME_STATE_ACTIVE) {
        PictoChatHistory *hist = psz_new(PICTOCHAT_HISTORY_BYTES);
        if (hist)
            hist = PictoChatHistory_Ctor(hist, PICTOCHAT_HISTORY_CAP);
        g_PictoChatSys.history_mgr = hist;
    }
    g_PictoChatSys.dirty_flag = 0;
    PictoChatSys_ClearCanvas();
    PictoChatSys_ResetToolbar();
    g_PictoChatSys.state_a = 0;
    g_PictoChatSys.state_b = 0;
}

// FUN_020a5148 - readable. matched: src/arm9/FUN_020a5148.c
/* Submit a menu request from an idle touch menu controller and begin an open transition. */
#include <psz_hud_sys.h>

void TouchMenu_SubmitRequest(TouchMenuController *ctrl, u32 request_id)
{
    if (ctrl->menu_state == HUD_MENU_STATE_IDLE) {
        ctrl->result_flag = 0;
        g_MenuMgrWords.active_request = request_id;
        SoundFade_Trigger(2, 2, 0);
        g_MenuMgrWords.transition_state = HUD_MENU_TRANS_OPEN;
    }
}

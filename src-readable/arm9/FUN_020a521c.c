// FUN_020a521c - readable. matched: src/arm9/FUN_020a521c.c
/* Cancel the active touch menu controller if present and start a close transition. */
#include <psz_hud_sys.h>

void TouchMenuMgr_Cancel(void)
{
    TouchMenuController *ctrl = g_MenuMgrRaw.controller;

    if (ctrl)
        ctrl->result_flag = 1;
    SoundFade_Trigger(2, 2, 0);
    g_MenuMgrRaw.transition_state = HUD_MENU_TRANS_CLOSE;
}

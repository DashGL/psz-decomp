// FUN_020a4be0 - readable. matched: src/arm9/FUN_020a4be0.c
/* Update touch menu input, process pending menu close transitions, and tick widgets. */
#include <psz_hud_sys.h>

void TouchMenu_Update(TouchMenuController *ctrl)
{
    if (ctrl->menu_state == HUD_MENU_STATE_IDLE) {
        if (g_MenuMgrState.request_pending && TouchMenu_CanTransition(ctrl)) {
            SoundFade_Trigger(2, 2, 0);
            ctrl->menu_state = HUD_MENU_STATE_CLOSING;
            g_MenuMgrState.transition_state = HUD_MENU_TRANS_CLOSE;
        } else {
            TouchMenu_PollInput(ctrl);
            if (ctrl->input_cooldown > 0)
                ctrl->input_cooldown -= 1;
        }
    }
    TouchMenu_TickWidgets(ctrl);
}

// FUN_020a5f7c - readable. matched: src/arm9/FUN_020a5f7c.c
/* Return 1 if the confirm button flag (slot 7) is pressed, 2 if cancel (slot 8), else 0. */
#include <psz_hud_sys.h>

#ifdef __cplusplus
extern "C" {
#endif

int TouchMenu_GetConfirmChoice(const TouchMenuController *ctrl)
{
    int confirm_pressed = Hud_BoolEnum(ctrl->btn_flags[7] & HUD_BTN_FLAG_PRESSED);
    if (confirm_pressed)
        return 1;
    {
        int cancel_pressed = Hud_BoolEnum(ctrl->btn_flags[8] & HUD_BTN_FLAG_PRESSED);
        if (cancel_pressed)
            return 2;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif

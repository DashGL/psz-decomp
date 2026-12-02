// FUN_020a53a8 - readable. matched: src/arm9/FUN_020a53a8.c
/* Clear the pressed/selected bit (0x0004) on an indexed touch menu button. */
#include <psz_hud_sys.h>

void TouchMenu_DeselectBtn(TouchMenuController *ctrl, u32 btn_idx)
{
    ctrl->btn_flags[btn_idx] &= ~HUD_BTN_FLAG_PRESSED;
}

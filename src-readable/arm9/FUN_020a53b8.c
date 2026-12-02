// FUN_020a53b8 - readable. matched: src/arm9/FUN_020a53b8.c
/* Set the locked/disabled bit (0x0010) on an indexed touch menu button. */
#include <psz_hud_sys.h>

void TouchMenu_LockBtn(TouchMenuController *ctrl, u32 btn_idx)
{
    ctrl->btn_flags[btn_idx] |= HUD_BTN_FLAG_LOCKED;
}

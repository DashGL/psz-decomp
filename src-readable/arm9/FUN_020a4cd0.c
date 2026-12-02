// FUN_020a4cd0 - readable. matched: src/arm9/FUN_020a4cd0.c
/* Clear a bitmask on an indexed touch menu button's 16-bit flag word. */
#include <psz_hud_sys.h>

void TouchMenu_ClearBtnMask(TouchMenuController *ctrl, u32 btn_idx, u32 flag_mask)
{
    ctrl->btn_flags[btn_idx] &= ~Hud_NarrowU16(flag_mask);
}

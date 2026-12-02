// FUN_020a4c9c - readable. matched: src/arm9/FUN_020a4c9c.c
/* Clear a touch button's pressed flag and invoke its callback if deferred to release. */
#include <psz_hud_sys.h>

void TouchBtn_OnRelease(int unused_ctx, const TouchBtnDesc *btn_desc, u16 *btn_flags)
{
    *btn_flags &= HUD_BTN_CLEAR_PRESSED_MASK;
    if (btn_desc->callback && (btn_desc->btn_attrs & HUD_BTN_DEFER_RELEASE_BIT))
        btn_desc->callback();
}

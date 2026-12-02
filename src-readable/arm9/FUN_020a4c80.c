// FUN_020a4c80 - readable. matched: src/arm9/FUN_020a4c80.c
/* Mark a touch button pressed and invoke its callback immediately unless deferred to release. */
#include <psz_hud_sys.h>

void TouchBtn_OnPress(void *unused_ctx, const TouchBtnDesc *btn_desc, u16 *btn_flags)
{
    *btn_flags |= HUD_BTN_FLAG_PRESSED;
    if (!(btn_desc->btn_attrs & HUD_BTN_DEFER_RELEASE_BIT)) {
        TouchBtnCallback action = btn_desc->callback;
        if (action)
            action();
    }
}

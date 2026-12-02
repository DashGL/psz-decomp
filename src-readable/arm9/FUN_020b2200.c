// FUN_020b2200 - readable. matched: src/arm9/FUN_020b2200.c
/* Copy the active touch sample into out_sample when active flag is set and state is 1 or 2. */
#include <psz_shop_ui.h>

#ifdef __cplusplus
extern "C" {
#endif

int TouchPad_ReadActiveSample(TouchPadState *pad, TouchSample *out_sample)
{
    int is_active = ShopUi_BoolInt((pad->flags & TOUCH_FLAG_ACTIVE) == TOUCH_FLAG_ACTIVE);

    if (is_active && ShopUi_TouchStateInRange(pad->state)) {
        TouchSample_Copy(out_sample, &pad->samples[pad->active_idx]);
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif

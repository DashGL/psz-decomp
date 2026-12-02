// FUN_020b2248 - readable. matched: src/arm9/FUN_020b2248.c
/* Copy the release touch sample into out_sample when release flag and pad state are active. */
#include <psz_shop_ui.h>

int TouchPad_ReadReleaseSample(TouchPadState *pad, TouchSample *out_sample)
{
    if (ShopUi_HasBitExact(pad->flags, TOUCH_FLAG_RELEASE)) {
        if (pad->state) {
            TouchSample_Copy(out_sample, &pad->samples[TOUCH_SAMPLE_RELEASE_IDX]);
            return 1;
        }
    }
    return 0;
}

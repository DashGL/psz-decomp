// FUN_020b2278 - readable. matched: src/arm9/FUN_020b2278.c
/* Forward cursor stepping to ListCursor_StepDefault when TOUCH_FLAG_CURSOR is enabled. */
#include <psz_shop_ui.h>

u32 TouchPad_StepCursor(TouchPadState *pad, u32 input_a, u32 input_b)
{
    if (ShopUi_HasBitExact(pad->flags, TOUCH_FLAG_CURSOR))
        return ListCursor_StepDefault(pad, input_a, input_b);
    return 0;
}

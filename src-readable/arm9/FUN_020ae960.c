// FUN_020ae960 - readable. matched: src/arm9/FUN_020ae960.c
/* Interpolate along the shortest angular arc between two 16-bit angles using an fx32 blend factor. */
#include <psz_ui_v3.h>

u16 ShopAngle_LerpWrapped(void *owner, u16 start_angle, u16 end_angle, fx32 blend_factor)
{
    u16 delta_angle = UiV3_SubAngleU16(end_angle, start_angle);

    if (delta_angle > SHOP_ANGLE_HALF_TURN) {
        delta_angle = UiV3_WrapComplementU16(delta_angle);
        return UiV3_SubAngleStepU16(start_angle, UiV3_MulFx12Round(delta_angle, blend_factor));
    }
    return UiV3_AddAngleStepU16(start_angle, UiV3_MulFx12Round(delta_angle, blend_factor));
}

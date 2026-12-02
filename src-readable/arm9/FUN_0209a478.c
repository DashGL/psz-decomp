// FUN_0209a478 - readable. matched: src/arm9/FUN_0209a478.c
/* Clamp a percentage to [0..100], convert it to a fixed-point ratio, and update the gauge. */
#include <psz_world_fx.h>

void FieldGauge_SetPercent(FieldGauge *gauge, s32 percent)
{
    fx32 ratio_numer;

    if (percent > FIELD_GAUGE_MAX_PERCENT)
        percent = FIELD_GAUGE_MAX_PERCENT;
    else if (percent < FIELD_GAUGE_MIN_PERCENT)
        percent = FIELD_GAUGE_MIN_PERCENT;
    ratio_numer = percent << FX32_SHIFT;
    FieldGauge_ApplyRatio(FieldGauge_ConvertRatio(FX_Div(ratio_numer, FIELD_GAUGE_MAX_FX)),
                          FIELD_GAUGE_SCALE_FLOAT);
    gauge->ratio_fx = FX_Div(ratio_numer, FIELD_GAUGE_MAX_FX);
}

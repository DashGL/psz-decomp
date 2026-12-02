// FUN_020b745c - readable. matched: src/arm9/FUN_020b745c.c
/* Return 1 if effect_sel is one of the special unit effect selectors (17, 18, 28, 29, 41..43). */
#include <psz_engine_v2.h>

s32 UnitEffect_IsSpecialSelector(void *ctx, u32 effect_sel)
{
    if (effect_sel == 17 || effect_sel == 18 || effect_sel == 28 ||
        effect_sel == 29 || effect_sel - UNIT_EFFECT_RANGE_BASE <= UNIT_EFFECT_RANGE_SPAN)
        return 1;
    return 0;
}

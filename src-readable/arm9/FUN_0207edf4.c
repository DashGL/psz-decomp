// FUN_0207edf4 - readable. matched: src/arm9/FUN_0207edf4.c
/* Scale an expanding effect's uniform size and expansion rate by the rational factor numer / denom. */
#include <psz_menu_sys.h>

void TechFxExpand_ScaleRatio(TechFxExpand *effect, s32 numer, s32 denom)
{
    VecFx32 next_scale;
    fx32 scaled_val = (numer * effect->base.scale.x) / denom;
    next_scale.x = scaled_val;
    next_scale.y = scaled_val;
    next_scale.z = scaled_val;
    effect->base.scale = next_scale;
    effect->scale_step = (effect->scale_step * numer) / denom;
}

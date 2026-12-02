// FUN_0207dd84 - readable. matched: src/arm9/FUN_0207dd84.c
/* Construct a kind-32a trail effect with zero velocity and full initial alpha. */
#include <psz_menu_sys.h>

TechFx32Trail *TechFx32Trail_Ctor(TechFx32Trail *trail)
{
    VecFx32 zero_vel;
    TechEffectBase_Ctor(trail);
    zero_vel.x = 0;
    zero_vel.y = 0;
    zero_vel.z = 0;
    trail->base.vtable = g_TechFx32TrailVtable;
    trail->vel = zero_vel;
    trail->fade_alpha = TECH_ALPHA_MAX;
    trail->phase = 0;
    trail->timer = 0;
    trail->color_id = 0;
    return trail;
}

// FUN_0207e470 - readable. matched: src/arm9/FUN_0207e470.c
/* Construct a kind-33 billboard burst effect with default fade and scale state. */
#include <psz_menu_sys.h>

TechFx33Burst *TechFx33Burst_Ctor(TechFx33Burst *burst)
{
    TechEffectBase_Ctor(burst);
    burst->base.vtable = g_TechFx33BurstVtable;
    burst->fade_step = TECH_ALPHA_MAX;
    burst->grow_frame = 0;
    burst->target_scale = 0;
    return burst;
}

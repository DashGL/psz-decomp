// FUN_0207e0b0 - readable. matched: src/arm9/FUN_0207e0b0.c
/* Construct a kind-32b technique projectile with full initial alpha. */
#include <psz_menu_sys.h>

TechProj32 *TechProj32_Ctor(TechProj32 *proj)
{
    TechProj_Ctor(&proj->proj);
    proj->proj.base.vtable = g_TechProj32Vtable;
    proj->fade_alpha = TECH_ALPHA_MAX;
    proj->phase = 0;
    proj->timer = 0;
    proj->color_id = 0;
    return proj;
}

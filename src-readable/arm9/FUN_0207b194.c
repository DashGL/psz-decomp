// FUN_0207b194 - readable. matched: src/arm9/FUN_0207b194.c
/* Construct a kind-19 technique projectile and zero its five state words. */
#include <psz_menu_sys.h>

TechProj19 *TechProj19_Ctor(TechProj19 *proj)
{
    TechProj_Ctor(&proj->proj);
    proj->proj.base.vtable = g_TechProj19Vtable;
    proj->state_a = 0;
    proj->state_b = 0;
    proj->state_c = 0;
    proj->state_d = 0;
    proj->state_e = 0;
    return proj;
}

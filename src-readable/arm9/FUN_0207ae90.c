// FUN_0207ae90 - readable. matched: src/arm9/FUN_0207ae90.c
/* Construct a kind-18 technique projectile and zero its trail counters. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj18_Ctor(TechProjExt2 *proj)
{
    TechProj_Ctor(&proj->proj);
    proj->proj.base.vtable = g_TechProj18Vtable;
    proj->sub_counter = 0;
    proj->sub_limit = 0;
    return proj;
}

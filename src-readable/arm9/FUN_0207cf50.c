// FUN_0207cf50 - readable. matched: src/arm9/FUN_0207cf50.c
/* Construct a kind-24 technique projectile and zero its extension counters. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj24_Ctor(TechProjExt2 *proj)
{
    TechProj_Ctor(&proj->proj);
    proj->proj.base.vtable = g_TechProj24Vtable;
    proj->sub_counter = 0;
    proj->sub_limit = 0;
    return proj;
}

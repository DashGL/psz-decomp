// FUN_0207a69c - readable. matched: src/arm9/FUN_0207a69c.c
/* Construct a kind-16 technique projectile and zero its extension counters. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj16_Ctor(TechProjExt2 *proj)
{
    TechProj_Ctor(&proj->proj);
    proj->proj.base.vtable = g_TechProj16Vtable;
    proj->sub_counter = 0;
    proj->sub_limit = 0;
    return proj;
}

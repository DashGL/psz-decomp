// FUN_0207e648 - readable. matched: src/arm9/FUN_0207e648.c
/* Construct a kind-102 arcing technique projectile and zero its gravity counters. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj102_Ctor(TechProjExt2 *proj)
{
    TechProj_Ctor(&proj->proj);
    proj->proj.base.vtable = g_TechProj102Vtable;
    proj->sub_counter = 0;
    proj->sub_limit = 0;
    return proj;
}

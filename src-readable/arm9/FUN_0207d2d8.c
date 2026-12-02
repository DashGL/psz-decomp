// FUN_0207d2d8 - readable. matched: src/arm9/FUN_0207d2d8.c
/* Construct a kind-25 technique projectile and clear its trigger flag. */
#include <psz_menu_sys.h>

TechProjExt1 *TechProj25_Ctor(TechProjExt1 *proj)
{
    TechProj_Ctor(&proj->proj);
    proj->proj.base.vtable = g_TechProj25Vtable;
    proj->triggered = 0;
    return proj;
}

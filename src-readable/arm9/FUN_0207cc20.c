// FUN_0207cc20 - readable. matched: src/arm9/FUN_0207cc20.c
/* Construct a kind-23 technique projectile and clear its trigger flag. */
#include <psz_menu_sys.h>

TechProjExt1 *TechProj23_Ctor(TechProjExt1 *proj)
{
    TechProj_Ctor(&proj->proj);
    proj->proj.base.vtable = g_TechProj23Vtable;
    proj->triggered = 0;
    return proj;
}

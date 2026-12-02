// FUN_0207a6bc - readable. matched: src/arm9/FUN_0207a6bc.c
/* Destroy a kind-16 technique projectile without freeing its memory. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj16_Dtor(TechProjExt2 *proj)
{
    proj->proj.base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(&proj->proj);
    TechEffectBase_Dtor(proj);
    return proj;
}

// FUN_0207aeb0 - readable. matched: src/arm9/FUN_0207aeb0.c
/* Destroy a kind-18 technique projectile without freeing its memory. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj18_Dtor(TechProjExt2 *proj)
{
    proj->proj.base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(&proj->proj);
    TechEffectBase_Dtor(proj);
    return proj;
}

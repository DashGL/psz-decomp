// FUN_0207c7b8 - readable. matched: src/arm9/FUN_0207c7b8.c
/* Destroy a kind-22 technique projectile without freeing its memory. */
#include <psz_menu_sys.h>

TechProj22 *TechProj22_Dtor(TechProj22 *proj)
{
    proj->proj.base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(&proj->proj);
    TechEffectBase_Dtor(proj);
    return proj;
}

// FUN_0207c7d4 - readable. matched: src/arm9/FUN_0207c7d4.c
/* Destroy a kind-22 technique projectile and free its heap allocation. */
#include <psz_menu_sys.h>

TechProj22 *TechProj22_DeletingDtor(TechProj22 *proj)
{
    proj->proj.base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(&proj->proj);
    TechEffectBase_Dtor(proj);
    psz_delete(proj);
    return proj;
}

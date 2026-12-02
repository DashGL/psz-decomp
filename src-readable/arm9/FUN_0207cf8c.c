// FUN_0207cf8c - readable. matched: src/arm9/FUN_0207cf8c.c
/* Destroy a kind-24 technique projectile and free its heap allocation. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj24_DeletingDtor(TechProjExt2 *proj)
{
    proj->proj.base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(&proj->proj);
    TechEffectBase_Dtor(proj);
    psz_delete(proj);
    return proj;
}

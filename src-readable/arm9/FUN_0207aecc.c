// FUN_0207aecc - readable. matched: src/arm9/FUN_0207aecc.c
/* Destroy a kind-18 technique projectile and free its heap allocation. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj18_DeletingDtor(TechProjExt2 *proj)
{
    proj->proj.base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(&proj->proj);
    TechEffectBase_Dtor(proj);
    psz_delete(proj);
    return proj;
}

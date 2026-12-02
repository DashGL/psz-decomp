// FUN_0207e684 - readable. matched: src/arm9/FUN_0207e684.c
/* Destroy a kind-102 arcing technique projectile and free its heap allocation. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj102_DeletingDtor(TechProjExt2 *proj)
{
    proj->proj.base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(&proj->proj);
    TechEffectBase_Dtor(proj);
    psz_delete(proj);
    return proj;
}

// FUN_0207e0f8 - readable. matched: src/arm9/FUN_0207e0f8.c
/* Destroy a kind-32b technique projectile and free its heap allocation. */
#include <psz_menu_sys.h>

TechProj32 *TechProj32_DeletingDtor(TechProj32 *proj)
{
    proj->proj.base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(&proj->proj);
    TechEffectBase_Dtor(proj);
    psz_delete(proj);
    return proj;
}

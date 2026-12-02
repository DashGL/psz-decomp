// FUN_0207a4f4 - readable. matched: src/arm9/FUN_0207a4f4.c
/* Destroy a base technique projectile and free its heap allocation. */
#include <psz_menu_sys.h>

TechProj *TechProj_DeletingDtor(TechProj *proj)
{
    proj->base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(proj);
    TechEffectBase_Dtor(proj);
    psz_delete(proj);
    return proj;
}

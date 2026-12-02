// FUN_0207a4d8 - readable. matched: src/arm9/FUN_0207a4d8.c
/* Destroy a base technique projectile without freeing its memory. */
#include <psz_menu_sys.h>

TechProj *TechProj_Dtor(TechProj *proj)
{
    proj->base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(proj);
    TechEffectBase_Dtor(proj);
    return proj;
}

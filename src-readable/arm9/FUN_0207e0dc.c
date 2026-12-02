// FUN_0207e0dc - readable. matched: src/arm9/FUN_0207e0dc.c
/* Destroy a kind-32b technique projectile without freeing its memory. */
#include <psz_menu_sys.h>

TechProj32 *TechProj32_Dtor(TechProj32 *proj)
{
    proj->proj.base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(&proj->proj);
    TechEffectBase_Dtor(proj);
    return proj;
}

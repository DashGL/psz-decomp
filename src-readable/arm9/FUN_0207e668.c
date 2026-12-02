// FUN_0207e668 - readable. matched: src/arm9/FUN_0207e668.c
/* Destroy a kind-102 arcing technique projectile without freeing its memory. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj102_Dtor(TechProjExt2 *proj)
{
    proj->proj.base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(&proj->proj);
    TechEffectBase_Dtor(proj);
    return proj;
}

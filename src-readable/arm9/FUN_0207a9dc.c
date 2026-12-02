// FUN_0207a9dc - readable. matched: src/arm9/FUN_0207a9dc.c
/* Destroy a kind-17 technique projectile, releasing its owner's cast handle if active. */
#include <psz_menu_sys.h>

TechProj17 *TechProj17_Dtor(TechProj17 *proj)
{
    proj->proj.base.vtable = g_TechProj17Vtable;
    if (TechActor_IsValidId(proj->proj.base.owner_id)) {
        void *cast_handle = TechActor_GetCastHandle(TechActor_FindById(g_TechActorTable, proj->proj.base.owner_id));
        if (cast_handle)
            TechActor_ReleaseCastHandle(cast_handle);
    }
    proj->proj.base.vtable = g_TechProjVtable;
    TechProj_ReleaseHitbox(&proj->proj);
    TechEffectBase_Dtor(proj);
    return proj;
}

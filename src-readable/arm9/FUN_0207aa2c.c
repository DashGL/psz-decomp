// FUN_0207aa2c - readable. matched: src/arm9/FUN_0207aa2c.c
/* Destroy a kind-17 technique projectile, release its owner's cast handle, and free its heap allocation. */
#include <psz_menu_sys.h>

TechProj17 *TechProj17_DeletingDtor(TechProj17 *proj)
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
    psz_delete(proj);
    return proj;
}

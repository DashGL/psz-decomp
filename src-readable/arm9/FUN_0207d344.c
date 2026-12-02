// FUN_0207d344 - readable. matched: src/arm9/FUN_0207d344.c
/* Destroy a kind-25 technique projectile, release its owner's cast handle, and free its heap allocation. */
#include <psz_menu_sys.h>

TechProjExt1 *TechProj25_DeletingDtor(TechProjExt1 *proj)
{
    proj->proj.base.vtable = g_TechProj25Vtable;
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

// FUN_0207cc3c - readable. matched: src/arm9/FUN_0207cc3c.c
/* Destroy a kind-23 technique projectile, releasing its owner's cast handle if active. */
#include <psz_menu_sys.h>

TechProjExt1 *TechProj23_Dtor(TechProjExt1 *proj)
{
    proj->proj.base.vtable = g_TechProj23Vtable;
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

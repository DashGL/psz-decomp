// FUN_0207b1c4 - readable. matched: src/arm9/FUN_0207b1c4.c
/* Destroy a kind-19 technique projectile, releasing its owner's cast handle if active. */
#include <psz_menu_sys.h>

TechProj19 *TechProj19_Dtor(TechProj19 *proj)
{
    proj->proj.base.vtable = g_TechProj19Vtable;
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

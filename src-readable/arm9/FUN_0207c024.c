// FUN_0207c024 - readable. matched: src/arm9/FUN_0207c024.c
/* Destroy a kind-21 chain effect, release the owner cast handle if no hop spawns, and free memory. */
#include <psz_menu_sys.h>

TechChain21 *TechChain21_DeletingDtor(TechChain21 *chain)
{
    chain->base.vtable = &g_TechChain21VtableRef;
    if (Tech_BoolInt(!TechChain21_SpawnStep(chain)) && TechActor_IsValidId(chain->base.owner_id)) {
        void *cast_handle = TechActor_GetCastHandle(TechActor_FindById(g_TechActorTableRef, chain->base.owner_id));
        if (cast_handle)
            TechActor_ReleaseCastHandle(cast_handle);
    }
    TechEffectBase_Dtor(chain);
    psz_delete(chain);
    return chain;
}

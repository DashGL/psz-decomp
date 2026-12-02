// FUN_0207bfd0 - readable. matched: src/arm9/FUN_0207bfd0.c
/* Destroy a kind-21 chain effect without freeing memory, releasing the owner cast handle if no hop spawns. */
#include <psz_menu_sys.h>

TechChain21 *TechChain21_Dtor(TechChain21 *chain)
{
    chain->base.vtable = g_TechChain21Vtable;
    if (Tech_BoolEnum(!TechChain21_SpawnStep(chain)) && TechActor_IsValidId(chain->base.owner_id)) {
        void *cast_handle = TechActor_GetCastHandle(TechActor_FindById(g_TechActorTable, chain->base.owner_id));
        if (cast_handle)
            TechActor_ReleaseCastHandle(cast_handle);
    }
    TechEffectBase_Dtor(chain);
    return chain;
}

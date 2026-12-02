// FUN_02048208 - readable. matched: src/arm9/FUN_02048208.c
/* Destroy and free a type-3 aura effect node. */
#include <psz_stage_v3.h>

AuraFxType3V3 *AuraFxType3_Delete(AuraFxType3V3 *node)
{
    void *mag_mgr;
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_AuraFxType3VtableV3);
    mag_mgr = MagMgr_GetInstanceV3();
    ActorObj_ClearVisibilityFlagV3(mag_mgr, node->base.owner_key, node);
    AuraFxBase_Dtor(&node->base);
    psz_delete(node);
    return node;
}

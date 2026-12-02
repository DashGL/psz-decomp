// FUN_02047b8c - readable. matched: src/arm9/FUN_02047b8c.c
/* Destroy and free a type-1 aura effect node. */
#include <psz_stage_v3.h>

AuraFxType1V3 *AuraFxType1_Delete(AuraFxType1V3 *node)
{
    void *mag_mgr;
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_AuraFxType1VtableV3);
    mag_mgr = MagMgr_GetInstanceV3();
    ActorObj_ClearVisibilityFlagV3(mag_mgr, node->base.owner_key, node);
    AuraFxBase_Dtor(&node->base);
    psz_delete(node);
    return node;
}

// FUN_02047b64 - readable. matched: src/arm9/FUN_02047b64.c
/* Destroy a type-1 aura effect node after clearing its visibility registration. */
#include <psz_stage_v3.h>

AuraFxType1V3 *AuraFxType1_Dtor(AuraFxType1V3 *node)
{
    void *mag_mgr;
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_AuraFxType1VtableV3);
    mag_mgr = MagMgr_GetInstanceV3();
    ActorObj_ClearVisibilityFlagV3(mag_mgr, node->base.owner_key, node);
    AuraFxBase_Dtor(&node->base);
    return node;
}

// FUN_020481e0 - readable. matched: src/arm9/FUN_020481e0.c
/* Destroy a type-3 aura effect node after clearing its visibility registration. */
#include <psz_stage_v3.h>

AuraFxType3V3 *AuraFxType3_Dtor(AuraFxType3V3 *node)
{
    void *mag_mgr;
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_AuraFxType3VtableV3);
    mag_mgr = MagMgr_GetInstanceV3();
    ActorObj_ClearVisibilityFlagV3(mag_mgr, node->base.owner_key, node);
    AuraFxBase_Dtor(&node->base);
    return node;
}

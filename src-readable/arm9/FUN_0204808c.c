// FUN_0204808c - readable. matched: src/arm9/FUN_0204808c.c
/* Destroy and free a type-2 aura effect node. */
#include <psz_stage_v3.h>

AuraFxType2V3 *AuraFxType2_Delete(AuraFxType2V3 *node)
{
    void *mag_mgr;
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_AuraFxType2VtableV3);
    mag_mgr = MagMgr_GetInstanceV3();
    ActorObj_ClearVisibilityFlagV3(mag_mgr, node->base.owner_key, node);
    AuraFxBase_Dtor(&node->base);
    psz_delete(node);
    return node;
}

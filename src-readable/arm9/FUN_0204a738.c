// FUN_0204a738 - readable. matched: src/arm9/FUN_0204a738.c
/* Drain and release every active node in the aura effect manager list. */
#include <psz_stage_v3.h>

AuraFxMgrV3 *AuraFxMgr_Dtor(AuraFxMgrV3 *mgr)
{
    AuraFxBaseV3 *cur;
    AuraFxBaseV3 *next_node;
    STAGE_V3_ASSIGN_VTABLE(mgr->vtable, g_AuraFxMgrVtableV3);
    while ((cur = mgr->head)) {
        next_node = cur->next;
        if (cur) {
            AuraFx_ReleaseNodeV3(cur);
            mgr->head = 0;
        }
        mgr->head = next_node;
    }
    mgr->head = 0;
    return mgr;
}

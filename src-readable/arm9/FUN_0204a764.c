// FUN_0204a764 - readable. matched: src/arm9/FUN_0204a764.c
/* Drain every active node in the aura effect manager list and free the manager. */
#include <psz_stage_v3.h>

AuraFxMgrV3 *AuraFxMgr_Delete(AuraFxMgrV3 *mgr)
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
    psz_delete(mgr);
    return mgr;
}

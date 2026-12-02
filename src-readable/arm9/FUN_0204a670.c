// FUN_0204a670 - readable. matched: src/arm9/FUN_0204a670.c
/* Release all unlocked primary effect nodes in the manager matching an owner key. */
#include <psz_stage_v3.h>

void AuraFxMgr_ReleaseByOwnerKey(AuraFxMgrV3 *mgr, u32 owner_key)
{
    AuraFxBaseV3 *cur = mgr->head;
    while (cur) {
        AuraFxBaseV3 *next_node = cur->next;
        if (cur->owner_key == owner_key && cur->node_kind == AURA_FX_KIND_PRIMARY && !(cur->flags & AURA_FX_FLAG_LOCKED))
            STAGE_V3_RELEASE_OPT(cur, AuraFx_ReleaseNodeV3);
        cur = next_node;
    }
}

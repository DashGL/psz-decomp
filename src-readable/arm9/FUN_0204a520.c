// FUN_0204a520 - readable. matched: src/arm9/FUN_0204a520.c
/* Tick all active weapon FX nodes, destroy expired nodes, and prune shared effect/weapon caches. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void WeaponFxMgr_UpdateAndPruneV5(WeaponFxMgrCppV5 *mgr)
{
    WeaponFxNodeCppV5 *cursor = mgr->head;

    while (cursor) {
        WeaponFxNodeCppV5 *node = cursor;
        cursor = cursor->next;
        node->OnTick();
        if (node->node_state == 0 || node->node_state == 1 || node->node_state == 3) {
            if (!STAGE_V5_HAS_FLAG(node->node_flags, FX_V5_FLAG_BIT1) || node->life_rem > 0) {
                if (node)
                    FX_V5_CALL_DELETE_NODE(node);
            }
        }
    }
    EffectBank_PruneA_V5();
    EffectBank_PruneB_V5();
    WeaponArchive_Reset();
}

#ifdef __cplusplus
}
#endif

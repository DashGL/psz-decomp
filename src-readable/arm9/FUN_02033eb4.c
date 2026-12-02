// FUN_02033eb4 - readable. matched: src/arm9/FUN_02033eb4.c
/* Walk stage area link nodes, activating destination objects when sources trigger, then post-process. */
#include <psz_stage_v5.h>

void StageAreaCtrl_ProcessLinksV5(StageAreaCtrlV5 *ctrl)
{
    StageLinkNodeV5 *link_node = ctrl->link_head;

    while (link_node) {
        s32 pair_count = link_node->count;
        s32 pair_idx;
        for (pair_idx = 0; pair_idx < pair_count; pair_idx++) {
            u32 src_id = link_node->pairs[pair_idx].src_id;
            u32 dst_id = link_node->pairs[pair_idx].dst_id;
            if (src_id != STAGE_V5_U16_NONE) {
                StageLinkTargetV5 *src_obj = StageAreaCtrl_FindTargetV5(ctrl, src_id);
                if (src_obj && (src_obj->triggered || EnemyObj_IsDefeatedV5(src_obj))) {
                    if (dst_id != STAGE_V5_U16_NONE)
                        StageAreaCtrl_ActivateDestV5(ctrl, dst_id, src_id);
                }
            } else if (dst_id != STAGE_V5_U16_NONE) {
                void *dst_obj = StageAreaCtrl_FindDirectV5(ctrl, dst_id);
                if (dst_obj)
                    StageAreaObj_TriggerV5(dst_obj);
            }
        }
        link_node = link_node->next;
    }
    StageAreaCtrl_PostProcessV5(ctrl);
}

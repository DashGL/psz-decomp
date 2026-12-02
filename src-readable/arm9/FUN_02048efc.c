// FUN_02048efc - readable. matched: src/arm9/FUN_02048efc.c
/* Tick a follow effect node and propagate its world position and rotation matrix to its child node. */
#include <psz_stage_v4.h>

s32 FxFollowNode_Update(FxFollowNodeV4 *node)
{
    s32 finished = AuraFxBase_UpdateBillboard(&node->base);
    if (!finished) {
        VecFx32 cur_pos = node->base.pos;
        MtxFx33 cur_rot = node->base.rot_mtx;
        AuraFxBaseV4 *child = node->child_node;
        if (child) {
            child->pos = cur_pos;
            child = node->child_node;
            child->rot_mtx = cur_rot;
        }
    }
    return finished;
}

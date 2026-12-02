// FUN_020482ac - readable. matched: src/arm9/FUN_020482ac.c
/* Advance a descending effect node by subtracting its Y speed and fading alpha down toward zero. */
#include <psz_stage_v4.h>

s32 FxDescendNode_Update(AuraFxDerivedV4 *node)
{
    s32 finished = AuraFxBase_UpdateBillboard(&node->base);
    if (!finished && AuraFx_IsStateFinishedV4(node)) {
        VecFx32 next_pos;
        s32 next_alpha;
        vec3_set(&next_pos, node->base.pos.x, node->base.pos.y - node->sub_a, node->base.pos.z);
        node->base.pos = next_pos;
        next_alpha = node->base.alpha_val - node->sub_b;
        if (next_alpha < 0)
            next_alpha = 0;
        node->base.alpha_val = next_alpha;
    }
    return finished;
}

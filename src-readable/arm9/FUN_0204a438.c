// FUN_0204a438 - readable. matched: src/arm9/FUN_0204a438.c
/* Update a simple aura effect node and bind its one-shot pre-draw callback when the model is ready. */
#include <psz_stage_v4.h>

s32 FxSimpleNode_UpdatePreDraw(AuraFxDerivedV4 *node)
{
    s32 finished = AuraFxBase_UpdateBillboard(&node->base);
    if (!finished && AuraFx_IsStateFinishedV4(node) && !node->sub_a && node->base.model_obj) {
        SceneRenderObj_SetPreDrawCbV4(node->base.model_obj, g_FxSimplePreDrawCbThumbV4);
        SceneRenderObj_SetPreDrawArgV4(node->base.model_obj, node);
        node->sub_a = 1;
    }
    return finished;
}

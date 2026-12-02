// FUN_02049f9c - readable. matched: src/arm9/FUN_02049f9c.c
/* Update a sound effect node and bind its pre-draw callback once when ready and enabled. */
#include <psz_stage_v4.h>

s32 FxSoundNode_UpdatePreDraw(FxSoundNodeV4 *node)
{
    s32 finished = FxSoundNode_BaseUpdateV4(node);
    if (!finished && AuraFx_IsStateFinishedV4(node) && !node->cb_bound && node->base.model_obj) {
        if (node->cb_enabled) {
            SceneRenderObj_SetPreDrawCbV4(node->base.model_obj, g_FxSoundPreDrawCbThumbV4);
            SceneRenderObj_SetPreDrawArgV4(node->base.model_obj, node);
        }
        node->cb_bound = 1;
    }
    return finished;
}

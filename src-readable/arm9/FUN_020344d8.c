// FUN_020344d8 - readable. matched: src/arm9/FUN_020344d8.c
/* Insert or append a render node onto the indexed stage render layer [0, 13). */
#include <psz_stage_col.h>

void StageRenderLayer_InsertNode(StageSceneCtrl *scene_ctrl, StageRenderNode *render_node, int layer_idx)
{
    if (render_node) {
        u32 is_valid = 0;
        do {
            if (layer_idx < 0)
                break;
            if (layer_idx >= STAGE_RENDER_LAYER_COUNT)
                break;
            is_valid = 1;
        } while (0);
        if (is_valid) {
            StageRenderNode **layer_head = &scene_ctrl->layers[layer_idx];
            if (!*layer_head)
                *layer_head = render_node;
            else
                StageRender_AppendNode(*layer_head, render_node);
        }
    }
}

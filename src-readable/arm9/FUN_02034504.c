// FUN_02034504 - readable. matched: src/arm9/FUN_02034504.c
/* Unlink render_node from the head of the indexed stage render layer [0, 13) when it is the head. */
#include <psz_stage_col.h>

void StageRenderLayer_RemoveHead(StageSceneCtrl *scene_ctrl, StageRenderNode *render_node, int layer_idx)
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
        if (is_valid)
            if (scene_ctrl->layers[layer_idx] == render_node)
                scene_ctrl->layers[layer_idx] = render_node->next;
    }
}

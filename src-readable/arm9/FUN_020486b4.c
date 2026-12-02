// FUN_020486b4 - readable. matched: src/arm9/FUN_020486b4.c
/* Configure radii, color selector, slot index, and layer flags on an aura layer node. */
#include <psz_stage_v3.h>

void AuraFxLayerNode_Init(AuraFxLayerNodeV3 *node, AuraFxReqBufV3 *req, s32 color_sel, u32 slot_idx, u32 single_mode)
{
    AuraFx_InitFromRequestV3(node, req, 0);
    node->rot_phase = 0;
    AuraFx_SetColorSelectorV3(node, color_sel);
    node->inner_radius = node->base.scale.x;
    node->outer_radius = node->inner_radius << 1;
    node->alpha_step = AURA_FX_LAYER_ALPHA_STEP;
    node->slot_index = slot_idx;
    node->single_mode = single_mode;
    node->base.flags |= AURA_FX_FLAG_LAYER_ACTIVE;
    AuraFxLayerNode_RefreshV3(node);
}

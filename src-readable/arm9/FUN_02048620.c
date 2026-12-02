// FUN_02048620 - readable. matched: src/arm9/FUN_02048620.c
/* Allocate, construct, and initialize a single aura layer effect node. */
#include <psz_stage_v3.h>

AuraFxLayerNodeV3 *AuraFxLayerNode_Create(AuraFxReqBufV3 *req, s32 color_sel, u32 slot_idx, u32 single_mode)
{
    AuraFxLayerNodeV3 *node = psz_new(AURA_FX_LAYER_NODE_SIZE);
    if (node)
        node = AuraFxLayerNode_Ctor(node);
    if (node)
        AuraFxLayerNode_Init(node, req, color_sel, slot_idx, single_mode);
    return node;
}

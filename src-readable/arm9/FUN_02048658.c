// FUN_02048658 - readable. matched: src/arm9/FUN_02048658.c
/* Construct an aura layer effect node with unit radii and default alpha ceiling. */
#include <psz_stage_v3.h>

AuraFxLayerNodeV3 *AuraFxLayerNode_Ctor(AuraFxLayerNodeV3 *node)
{
    FxNodeBase_CtorV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_AuraFxLayerNodeVtableV3);
    node->inner_radius = FX32_ONE;
    node->outer_radius = FX32_ONE;
    node->alpha_step = AURA_FX_MAX_ALPHA;
    node->slot_index = 0;
    node->rot_phase = 0;
    node->single_mode = 0;
    return node;
}

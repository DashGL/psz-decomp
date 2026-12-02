// FUN_0204a028 - readable. matched: src/arm9/FUN_0204a028.c
/* Construct a scaled effect node with sentinel target ID and unit initial scale. */
#include <psz_stage_v3.h>

FxScaleNodeV3 *FxScaleNode_Ctor(FxScaleNodeV3 *node)
{
    FxNodeBase_CtorV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_FxScaleNodeVtableV3);
    node->target_id = STAGE_V3_SENTINEL_NONE;
    node->param_a = 0;
    node->param_b = 0;
    vec3_set(&node->init_scale, FX32_ONE, FX32_ONE, FX32_ONE);
    return node;
}

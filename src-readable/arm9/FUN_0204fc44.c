// FUN_0204fc44 - readable. matched: src/arm9/FUN_0204fc44.c
/* Construct a Mag effect node with cleared state, reset FX config, and default handles. */
#include <psz_stage_v3.h>

MagEffectNodeV3 *MagEffectNode_Ctor(MagEffectNodeV3 *node)
{
    FxNode_InitBaseV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_MagEffectNodeVtableV3);
    node->state_a = 0;
    node->state_b = 0;
    node->state_c = 0;
    AuraFxConfig_ResetV3(node->fx_config);
    node->col_handle = STAGE_V3_HANDLE_NONE;
    node->slot_a = STAGE_V3_HANDLE_NONE;
    node->slot_b = STAGE_V3_HANDLE_NONE;
    node->slot_c = STAGE_V3_HANDLE_NONE;
    node->weight = MAG_EFFECT_DEF_WEIGHT;
    node->active_flag = 0;
    return node;
}

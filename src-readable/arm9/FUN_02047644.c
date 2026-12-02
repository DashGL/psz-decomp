// FUN_02047644 - readable. matched: src/arm9/FUN_02047644.c
/* Construct a technique aura base node via the factory constructor entry. */
#include <psz_stage_v3.h>

TechAuraBaseV3 *TechAuraBase_CtorAlt(TechAuraBaseV3 *node)
{
    FxNodeBase_CtorV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_TechAuraBaseVtableV3);
    node->target_obj = 0;
    node->param_val = 0;
    return node;
}

// FUN_02047624 - readable. matched: src/arm9/FUN_02047624.c
/* Construct a technique aura base node with its vtable and cleared fields. */
#include <psz_stage_v3.h>

TechAuraBaseV3 *TechAuraBase_Ctor(TechAuraBaseV3 *node)
{
    FxNodeBase_CtorV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_TechAuraBaseVtableV3);
    node->target_obj = 0;
    node->param_val = 0;
    return node;
}

// FUN_02047b3c - readable. matched: src/arm9/FUN_02047b3c.c
/* Construct a type-1 aura effect node with default parameter ID and cleared timers. */
#include <psz_stage_v3.h>

AuraFxType1V3 *AuraFxType1_Ctor(AuraFxType1V3 *node)
{
    FxNodeBase_CtorV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_AuraFxType1VtableV3);
    node->param_id = AURA_FX_TYPE1_PARAM_ID;
    node->timer_a = 0;
    node->timer_b = 0;
    return node;
}

// FUN_0204a318 - readable. matched: src/arm9/FUN_0204a318.c
/* Construct a simple derived effect node over the base effect node. */
#include <psz_stage_v3.h>

AuraFxBaseV3 *FxSimpleNode_Ctor(AuraFxBaseV3 *node)
{
    FxNodeBase_CtorV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->vtable, g_FxSimpleNodeVtableV3);
    return node;
}

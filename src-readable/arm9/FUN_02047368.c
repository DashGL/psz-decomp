// FUN_02047368 - readable. matched: src/arm9/FUN_02047368.c
/* Construct an alternate base effect node with default vtable and cleared state flag. */
#include <psz_stage_v3.h>

FxNodeBaseV3 *FxNodeBase_CtorAlt(FxNodeBaseV3 *node)
{
    FxNode_InitBaseV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_FxNodeBaseVtableV3);
    node->state_flag = 0;
    return node;
}

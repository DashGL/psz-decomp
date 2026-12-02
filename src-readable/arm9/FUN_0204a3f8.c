// FUN_0204a3f8 - readable. matched: src/arm9/FUN_0204a3f8.c
/* Construct a callback effect node with cleared fired flag and tag ID. */
#include <psz_stage_v3.h>

FxCallbackNodeV3 *FxCallbackNode_Ctor(FxCallbackNodeV3 *node)
{
    FxNodeBase_CtorV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_FxCallbackNodeVtableV3);
    node->fired = 0;
    node->tag_id = 0;
    return node;
}

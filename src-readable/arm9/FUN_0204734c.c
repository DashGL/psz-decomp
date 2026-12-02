// FUN_0204734c - readable. matched: src/arm9/FUN_0204734c.c
/* Construct a base effect node with its vtable and zeroed extra state word. */
#include <psz_stage_v2.h>

FxNodeBaseV2 *FxNodeBase_Ctor(FxNodeBaseV2 *node)
{
    FxNode_InitBase(node);
    node->vtable = g_FxNodeBaseVtable;
    node->extra_state = 0;
    return node;
}

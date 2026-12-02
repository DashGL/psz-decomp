// FUN_020474fc - readable. matched: src/arm9/FUN_020474fc.c
/* Construct a sub-effect node A instance with its derived vtable and kind tag. */
#include <psz_stage_v2.h>

FxNodeBaseV2 *FxNodeSubA_Ctor(FxNodeBaseV2 *node)
{
    FxNodeBase_Ctor(node);
    node->vtable = g_FxNodeSubAVtable;
    node->kind = FX_NODE_SUBA_KIND;
    return node;
}

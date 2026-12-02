// FUN_020474cc - readable. matched: src/arm9/FUN_020474cc.c
/* Allocate, construct, bind source, and register a sub-effect node A instance. */
#include <psz_stage_v2.h>

FxNodeBaseV2 *FxNodeSubA_Create(void *source)
{
    FxNodeBaseV2 *node = psz_new(FX_NODE_SUBA_SIZE);
    if (node)
        node = FxNodeSubA_Ctor(node);
    if (node) {
        FxNodeSubA_BindSource(node, source, 2);
        FxNodeSubA_Register(node);
    }
    return node;
}

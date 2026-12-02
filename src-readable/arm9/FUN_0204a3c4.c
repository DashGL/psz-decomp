// FUN_0204a3c4 - readable. matched: src/arm9/FUN_0204a3c4.c
/* Allocate, construct, and initialize a tagged callback effect node. */
#include <psz_stage_v3.h>

FxCallbackNodeV3 *FxCallbackNode_Create(void *req, const u16 *tag_ptr, s32 mode)
{
    FxCallbackNodeV3 *node = psz_new(FX_CALLBACK_NODE_SIZE);
    if (node)
        node = FxCallbackNode_Ctor(node);
    if (node) {
        AuraFx_InitFromRequestV3(node, req, mode);
        node->tag_id = *tag_ptr;
    }
    return node;
}

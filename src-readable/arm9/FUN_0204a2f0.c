// FUN_0204a2f0 - readable. matched: src/arm9/FUN_0204a2f0.c
/* Allocate a default 0x104-byte aura effect node, construct it, and bind its initial descriptor. */
#include <psz_stage_v5.h>

void *AuraFx_CreateDefaultNodeV5(void *desc)
{
    void *node = psz_new(FX_V5_NODE_ALLOC_SIZE);

    if (node)
        node = AuraFx_SubInitDefaultV5(node);
    if (node)
        AuraFx_InitCommonV5(node, desc, 0);
    return node;
}

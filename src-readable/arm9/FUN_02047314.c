// FUN_02047314 - readable. matched: src/arm9/FUN_02047314.c
/* Allocate, construct, and initialize a base effect node when the effect manager is active. */
#include <psz_stage_v2.h>

FxNodeBaseV2 *FxNodeBase_Create(void *param_a, void *param_b)
{
    FxNodeBaseV2 *node = 0;
    if (g_FxManager) {
        node = psz_new(FX_NODE_BASE_SIZE);
        if (node)
            node = FxNodeBase_CtorAlt(node);
        if (node)
            FxNodeBase_InitParams(node, param_a, param_b);
    }
    return node;
}

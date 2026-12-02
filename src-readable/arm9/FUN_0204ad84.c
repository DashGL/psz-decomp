// FUN_0204ad84 - readable. matched: src/arm9/FUN_0204ad84.c
/* Allocate, construct, and initialize a base aura effect node when the manager is active. */
#include <psz_stage_v3.h>

AuraFxBaseV3 *AuraFxBase_Create(void *req, void *owner)
{
    AuraFxBaseV3 *node = 0;
    if (g_AuraFxMgrV3) {
        node = psz_new(AURA_FX_BASE_SIZE);
        if (node)
            node = AuraFxBase_CtorV3(node);
        if (node)
            AuraFxBase_InitV3(node, req, owner);
    }
    return node;
}

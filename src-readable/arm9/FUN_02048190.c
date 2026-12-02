// FUN_02048190 - readable. matched: src/arm9/FUN_02048190.c
/* Allocate, construct, and initialize a type-3 aura effect node. */
#include <psz_stage_v3.h>

AuraFxType3V3 *AuraFxType3_Create(void *req, void *target)
{
    AuraFxType3V3 *node = psz_new(AURA_FX_TYPE3_SIZE);
    if (node)
        node = AuraFxType3_Ctor(node);
    if (node)
        AuraFxType3_InitV3(node, req, target);
    return node;
}

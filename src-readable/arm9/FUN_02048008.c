// FUN_02048008 - readable. matched: src/arm9/FUN_02048008.c
/* Allocate, construct, and activate a type-2 aura effect node. */
#include <psz_stage_v3.h>

AuraFxType2V3 *AuraFxType2_Create(void *req, u32 mode_param)
{
    AuraFxType2V3 *node = psz_new(AURA_FX_TYPE2_SIZE);
    if (node)
        node = AuraFxType2_Ctor(node);
    if (node) {
        AuraFx_InitFromRequestV3(node, req, 1);
        node->mode_param = mode_param;
        node->base.flags |= AURA_FX_FLAG_ACTIVE;
    }
    return node;
}

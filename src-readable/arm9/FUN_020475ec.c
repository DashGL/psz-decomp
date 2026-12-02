// FUN_020475ec - readable. matched: src/arm9/FUN_020475ec.c
/* Allocate, construct, and initialize a base technique aura effect node. */
#include <psz_stage_v3.h>

TechAuraBaseV3 *TechAuraBase_Create(void *req, u32 param_val)
{
    TechAuraBaseV3 *node = psz_new(TECH_AURA_BASE_SIZE);
    if (node)
        node = TechAuraBase_CtorAlt(node);
    if (node) {
        AuraFx_InitFromRequestV3(node, req, 0);
        node->target_obj = 0;
        node->param_val = param_val;
    }
    return node;
}

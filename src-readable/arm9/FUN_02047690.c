// FUN_02047690 - readable. matched: src/arm9/FUN_02047690.c
/* Initialize a technique aura base node from its request and store its parameter. */
#include <psz_stage_v3.h>

void TechAuraBase_Init(TechAuraBaseV3 *node, void *req, u32 param_val)
{
    AuraFx_InitFromRequestV3(node, req, 0);
    node->target_obj = 0;
    node->param_val = param_val;
}

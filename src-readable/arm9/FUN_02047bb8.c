// FUN_02047bb8 - readable. matched: src/arm9/FUN_02047bb8.c
/* Initialize a Type-1 AuraFxNode via the base request initializer and store type-1 fields. */
#include <psz_combat.h>

void AuraFxType1_Init(AuraFxNode *node, AuraFxRequest *req, u32 extra_arg)
{
    AuraFx_InitFromRequest(node, req, AURAFX_TYPE1_KIND);
    node->type1_param = req->type1_param;
    node->type1_state = 0;
    node->type1_arg = extra_arg;
}

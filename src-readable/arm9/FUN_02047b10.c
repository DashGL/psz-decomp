// FUN_02047b10 - readable. matched: src/arm9/FUN_02047b10.c
/* Allocate, construct, and initialize a Type-1 AuraFxNode from a request and extra argument. */
#include <psz_combat.h>

AuraFxNode *AuraFxType1_Create(AuraFxRequest *req, u32 extra_arg)
{
    AuraFxNode *node = psz_new(AURAFX_TYPE1_OBJ_BYTES);

    if (node)
        node = AuraFxType1_Ctor(node);
    if (node)
        AuraFxType1_Init(node, req, extra_arg);
    return node;
}

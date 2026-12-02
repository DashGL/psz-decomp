// FUN_020473e8 - readable. matched: src/arm9/FUN_020473e8.c
/* Initialize an AuraFxNode from an AuraFxRequest, setting owner key, flags, and attach parameter. */
#include <psz_combat.h>

void AuraFx_InitFromRequest(AuraFxNode *node, AuraFxRequest *req, s32 kind)
{
    node->owner_key = req->owner_key;
    AuraFxBase_InitFromRequest(node, req, kind);
    AuraFx_SetupVisual(node);
    node->flags = req->flags_init;
    node->attach_param = req->attach_param;
}

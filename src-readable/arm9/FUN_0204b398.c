// FUN_0204b398 - readable. matched: src/arm9/FUN_0204b398.c
/* Mark an AuraFxNode active (state 5) and prepend it onto the global AuraFxMgr list. */
#include <psz_combat.h>

void AuraFx_RegisterActive(AuraFxNode *node)
{
    node->state = AURAFX_STATE_ACTIVE;
    AuraFxMgr_PrependChain(AuraFxMgr_GetInstance(), node);
}

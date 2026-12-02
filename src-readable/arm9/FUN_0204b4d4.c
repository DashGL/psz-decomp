// FUN_0204b4d4 - readable. matched: src/arm9/FUN_0204b4d4.c
/* Clear the looping flag bit and secondary duration timer on an AuraFxNode. */
#include <psz_combat.h>

AuraFxNode *AuraFx_Destroy(AuraFxNode *node)
{
    node->flags &= ~AURAFX_FLAG_LOOPING;
    node->sub_duration = 0;
    return node;
}

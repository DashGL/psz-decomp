// FUN_0204770c - readable. matched: src/arm9/FUN_0204770c.c
/* Return 1 when an AuraFxNode has reached the finished state (state == 4). */
#include <psz_combat.h>

s32 AuraFx_IsStateFinished(AuraFxNode *node)
{
    if (node->state == AURAFX_STATE_FINISHED)
        return 1;
    return 0;
}

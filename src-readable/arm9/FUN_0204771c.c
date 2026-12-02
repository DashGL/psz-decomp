// FUN_0204771c - readable. matched: src/arm9/FUN_0204771c.c
/* Return 1 when an AuraFxNode's primary duration timer has expired (< 0). */
#include <psz_combat.h>

s32 AuraFx_IsTimerExpired(AuraFxNode *node)
{
    if (node->duration < 0)
        return 1;
    return 0;
}

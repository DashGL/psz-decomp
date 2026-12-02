// FUN_0204a580 - readable. matched: src/arm9/FUN_0204a580.c
/* Return the global AuraFxMgr singleton pointer. */
#include <psz_combat.h>

AuraFxMgr *AuraFxMgr_GetInstance(void)
{
    return g_AuraFxMgr;
}

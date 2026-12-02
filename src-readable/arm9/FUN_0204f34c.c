// FUN_0204f34c - readable. matched: src/arm9/FUN_0204f34c.c
/* Clear the active_flag word on the global AuraFxMgr singleton. */
#include <psz_combat.h>

void AuraFxMgr_ClearActiveFlag(void)
{
    AuraFxMgr_GetInstance()->active_flag = 0;
}

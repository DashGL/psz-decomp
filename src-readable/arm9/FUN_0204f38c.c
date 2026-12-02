// FUN_0204f38c - readable. matched: src/arm9/FUN_0204f38c.c
/* Flush pending zone operations and reset active stage timers. */
#include <psz_stage_v3.h>

void MagMgr_ResetStage(void)
{
    ZoneMgr_FlushPendingV3(MagStage_GetInfoV3());
    ZoneMgr_ResetActiveSlotV3();
    SpawnTimerMgr_ResetAllV3(SpawnTimerMgr_GetInstanceV3());
}

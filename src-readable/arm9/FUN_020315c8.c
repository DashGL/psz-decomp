// FUN_020315c8 - readable. matched: src/arm9/FUN_020315c8.c
/* Reset stage battle subsystems, the global event manager, and the stage flag service. */
#include <psz_stage_v2.h>

void StageSession_ResetAll(void)
{
    StageBattle_ResetA();
    StageBattle_ResetB();
    StageEventMgr_Reset(g_StageEventMgr);
    StageFlagSvc_Reset(StageFlagSvc_GetInstance());
}

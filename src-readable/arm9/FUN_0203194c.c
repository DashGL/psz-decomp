// FUN_0203194c - readable. matched: src/arm9/FUN_0203194c.c
/* Flush stage runtime context, world manager, and trigger service during teardown. */
#include <psz_stage_v2.h>

void StageRuntime_ShutdownStep(void)
{
    StageRuntime_Flush(g_StageRuntimeCtx);
    StageWorldMgr_Flush(StageWorldMgr_Get());
    StageTriggerSvc_Get();
    StageTriggerSvc_Flush();
}

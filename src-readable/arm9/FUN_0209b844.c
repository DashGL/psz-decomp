// FUN_0209b844 - readable. matched: src/arm9/FUN_0209b844.c
/* Forward StageTrapObj action execution to StageTrapObj_ExecuteAction. */
#include <psz_world_fx.h>

void StageTrapObj_TriggerAction(StageTrapObj *trap_obj)
{
    StageTrapObj_ExecuteAction(trap_obj);
}

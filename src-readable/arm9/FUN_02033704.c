// FUN_02033704 - readable. matched: src/arm9/FUN_02033704.c
/* Return 1 when the global stage script manager exists and its step counter is below 10. */
#include <psz_stage_ext.h>

s32 StageScript_IsBelowWaitLimit(void)
{
    StageScriptState *script = g_StageScriptMgr;
    if (script) {
        if (script->step_counter < STAGE_SCRIPT_WAIT_LIMIT)
            return 1;
        return 0;
    }
    return 0;
}

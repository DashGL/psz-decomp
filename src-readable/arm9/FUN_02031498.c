// FUN_02031498 - readable. matched: src/arm9/FUN_02031498.c
/* Execute the script state's pending command and transition to phase 2 or 3 on completion. */
#include <psz_stage_col.h>

void StageScript_AdvanceStep(StageScriptState *script)
{
    u32 pending_cmd = script->pending_cmd;
    if (pending_cmd) {
        StageScript_ExecCmd(script, pending_cmd);
        if (script->phase != 11) {
            StageScript_NotifySystem(1, 2, 0);
            script->phase = 2;
        }
    } else
        script->phase = 3;
}

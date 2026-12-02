// FUN_020313e0 - readable. matched: src/arm9/FUN_020313e0.c
/* Advance and commit a stage script state, snap screen fade, and enter active phase 4. */
#include <psz_stage_ext.h>

void StageScript_ActivatePhase(StageScriptState *script)
{
    script->flag_a = 1;
    script->flag_b = 1;
    script->timer = 0;
    StageExt_ScriptAdvance(script);
    StageExt_ScreenFadeSnapWhite(0);
    StageExt_ScriptCommit(script);
    script->active = 1;
    script->phase = STAGE_SCRIPT_PHASE_ACTIVE;
}

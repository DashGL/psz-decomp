// FUN_020a355c - readable. matched: src/arm9/FUN_020a355c.c
/* Evaluate one of eight animation or pulse-flag conditions on a stage pulse-gate object. */
#include <psz_ui_v5.h>

s32 StagePulseGateObj_CheckCondition(StagePulseGateObj *gate, s32 cond_mode)
{
    if (cond_mode == 0) {
        if (StageAnim_IsComplete(gate->anim_a))
            return 1;
    } else if (cond_mode == 1) {
        if (StageAnim_IsComplete(gate->anim_c))
            return 1;
    } else if (cond_mode == 2) {
        if (!StageAnim_IsComplete(gate->anim_c))
            return 1;
    } else if (cond_mode == 5) {
        if (gate->pulse_flags & STAGE_PULSE_FLAG_ON)
            return 1;
    } else if (cond_mode == 4) {
        if (!(gate->pulse_flags & STAGE_PULSE_FLAG_ON))
            return 1;
    } else if (cond_mode == 3) {
        if (StageAnim_IsComplete(gate->anim_b))
            return 1;
    } else if (cond_mode == 6) {
        if (StageAnim_IsComplete(gate->anim_d))
            return 1;
    } else if (cond_mode == 7) {
        if (!StageAnim_IsComplete(gate->anim_d))
            return 1;
    }
    return 0;
}

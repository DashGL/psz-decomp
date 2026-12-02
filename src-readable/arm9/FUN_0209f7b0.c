// FUN_0209f7b0 - readable. matched: src/arm9/FUN_0209f7b0.c
/* Evaluate a stage lock-gate's unlock, animation, or key-audio condition for the requested mode. */
#include <psz_ui_v5.h>

s32 StageLockGateObj_CheckCondition(StageLockGateObj *gate, s32 cond_mode)
{
    switch (cond_mode) {
    case 0:
        if (StageAnim_IsComplete(gate->anim_a))
            return 1;
        break;
    case 1:
        if (gate->unlocked_flag || UI_IS_NONZERO(StageFlag_TestBit0(gate->flag_byte_ptr)))
            return 1;
        break;
    case 2:
        if (StageAnim_IsComplete(gate->anim_b))
            return 1;
        break;
    case 3:
        if (*gate->key_id_ptr != STAGE_LOCK_GATE_KEY_NONE) {
            if (gate->cooldown_ticks <= 0 &&
                StageAudio_CheckCondition(g_StageAudioCtrl, STAGE_LOCK_GATE_AUDIO_GROUP, STAGE_LOCK_GATE_AUDIO_LEVEL, *gate->key_id_ptr))
                return 1;
        } else
            return 1;
        break;
    }
    return 0;
}

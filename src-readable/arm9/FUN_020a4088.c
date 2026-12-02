// FUN_020a4088 - readable. matched: src/arm9/FUN_020a4088.c
/* Evaluate numbered stage gate trigger conditions (0..8) from sensor states and descriptor mode flags. */
#include <psz_ui_v6.h>

s32 StageGateObj_EvalCondition(StageGateEvalObj *gate, s32 cond_id)
{
    if (cond_id == 0) {
        if (UiV6_InputIsHeld(gate->sensor_0))
            return 1;
    } else if (cond_id == 2) {
        if (UiV6_InputIsHeld(gate->sensor_2) && gate->desc->gate_mode == 0)
            return 1;
    } else if (cond_id == 3) {
        if (UiV6_InputIsHeld(gate->sensor_2) && gate->desc->gate_mode == 1)
            return 1;
    } else if (cond_id == 4) {
        if (!UiV6_InputIsHeld(gate->sensor_2))
            return 1;
    } else if (cond_id == 1) {
        if (UiV6_InputIsHeld(gate->sensor_1))
            return 1;
    } else if (cond_id == 6) {
        if (gate->gate_flags & 1u)
            return 1;
    } else if (cond_id == 7) {
        if (UiV6_InputIsHeld(gate->sensor_7))
            return 1;
    } else if (cond_id == 8) {
        if (!UiV6_InputIsHeld(gate->sensor_7))
            return 1;
    } else if (cond_id == 5) {
        if (UiV6_InputIsHeld(gate->sensor_5))
            return 1;
    }
    return 0;
}

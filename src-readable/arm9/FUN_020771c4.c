// FUN_020771c4 - readable. matched: src/arm9/FUN_020771c4.c
/* On area state 0, start the gate's open animation if area flags allow it and clear the unlock bit. */
#include <psz_gameplay_v4.h>

void FieldGateObj_OnAreaState(FieldGateObj *gate, s32 state_mode)
{
    if (state_mode == 0) {
        u32 area_desc[5];
        Gp4_ReadAreaDesc(area_desc, g_AreaGlobalInfo);
        if (Gp4_AreaIsGateOpen(area_desc) && !Gp4_SubModelIsPlaying(gate->model_sub))
            Gp4_SubModelPlayAnim(gate->model_sub, 1, 0);
        gate->gate_flags &= ~FIELD_GATE_FLAG_UNLOCKED;
    }
}

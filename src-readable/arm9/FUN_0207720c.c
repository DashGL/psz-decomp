// FUN_0207720c - readable. matched: src/arm9/FUN_0207720c.c
/* Unlock a locked field gate and play its unlock sound effect when its stage signal fires. */
#include <psz_gameplay_v4.h>

void FieldGateObj_UpdateUnlock(FieldGateObj *gate)
{
    if (!(gate->gate_flags & FIELD_GATE_FLAG_UNLOCKED) && Gp4_QuestCheckStageFlag(0)) {
        s32 signal_mode = Gp4_FieldGateGetSignalMode(gate);
        if (Gp4_QueryFieldSignal(g_FieldSignalMgr, FIELD_GATE_SIGNAL_KIND, signal_mode)) {
            Gp4_SoundPlaySeEx(FIELD_GATE_SE_GROUP, 1, 0, 0, FIELD_SOUND_HANDLE_NONE);
            gate->gate_flags |= FIELD_GATE_FLAG_UNLOCKED;
        }
    }
}

// FUN_020a2f6c - readable. matched: src/arm9/FUN_020a2f6c.c
/* Advance a stage boss-gate object across phases 1, 3, and 4, ticking timers and sending activation sync. */
#include <psz_ui_v7.h>

void StageBossGateObj_Update(StageBossGateObj *gate)
{
    if (gate->phase == 1) {
        if (g_LocalPlayerUnk && LocalPlayer_IsTriggered(g_LocalPlayerUnk))
            gate->gate_flags |= 4;
    } else if (gate->phase == 3) {
        if (gate->phase_timer > gate->phase_limit) {
            if (!UIV7_ENUM_BIT(*gate->state_flags, 2))
                UIV7_VOLATILE_U8(*gate->state_flags) |= 2;
        } else
            ++gate->phase_timer;
    } else if (gate->phase == 4) {
        if (gate->phase_timer > STAGE_BOSSGATE_SYNC_FRAMES) {
            if (!UIV7_ENUM_BIT(*gate->state_flags, 4) &&
                !UIV7_ENUM_BIT(*gate->state_flags, 8) &&
                !(gate->gate_flags & 2)) {
                s32 obj_key;
                s32 sync_pkt[3];

                FieldObj_BuildKey(&obj_key, gate);
                BossGatePacket_Build(sync_pkt, &obj_key, UIV7_TO_S8(FieldObj_GetObjectId(gate)), 1);
                NetTransport_Send(sync_pkt);
                gate->gate_flags |= 2;
            }
        } else
            ++gate->phase_timer;
        StageBossGate_UpdateFx(gate);
        StageBossGate_UpdateCollision(gate);
    }
    FieldObj_UpdateBase(gate);
}

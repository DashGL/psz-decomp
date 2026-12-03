// FUN_0209d38c - readable. matched: src/arm9/FUN_0209d38c.c
//
// Updates a stage gate object each tick: in state 1 checks trigger activation
// and sends an open packet; in state 2 spawns up to three randomized debris
// explosion effects around the gate before firing the completion sound effect.

#include "psz_game_v10.h"

void StageGate_UpdateSequence(G10StageGateObj *gate)
{
    G10GateDebrisDesc desc;
    u8 packet[12];
    VecFx32 base, pos, scale, sound_pos;
    u8 obj_key[4];
    u16 angle;
    int scale_x, scale_y, scale_z;

    if (gate->state == 1) {
        if (G10_StageTriggerIsActive(gate->trig_slot_3)) {
            int active = 1;

            if ((*gate->state_ptr & 1) == 0)
                active = 0;
            if (active == 0) {
                if ((gate->gate_flags & 1) == 0) {
                    G10_StageObjReadCode(obj_key, gate);
                    G10_GateBuildPacket(packet, obj_key, 0);
                    G10_NetQueueStagePacket(packet);
                    gate->gate_flags |= 1;
                    G10_StageTriggerSetState(gate->trig_slot_2, 1, 0);
                }
            }
        }
    } else if (gate->state == 2) {
        if (gate->gate_state_1 < 3) {
            gate->gate_state_0++;
            if (gate->gate_state_0 > 2) {
                int idx, tbl_idx, dx, dz;

                gate->gate_state_0 -= G10_GateRandBound(G10_LcgStateDat, 4) + 1;
                angle = G10_GateRandBound(G10_LcgStateDat, 0);
                scale_x = FX_Div(G10_GateRandBound(G10_LcgStateDat, 0xfff), 0x5000) + 7373;
                scale_y = FX_Div(G10_GateRandBound(G10_LcgStateDat, 0xfff), 0x5000) + 7373;
                scale_z = FX_Div(G10_GateRandBound(G10_LcgStateDat, 0xfff), 0x5000) + 7373;

                desc.h0 = 0xffff;
                desc.h2 = 0xffff;
                for (idx = 0; idx < 5; idx++)
                    desc.h4[idx] = 0xffff;
                desc.w10 = -1;
                desc.w14 = -1;
                desc.w18 = 0x1000;
                desc.flags = 0;
                vec3_set(&desc.pos, 0, 0, 0);
                vec3_set(&desc.scale, 0x1000, 0x1000, 0x1000);
                desc.rot[0] = 0;
                desc.rot[1] = 0;
                desc.rot[2] = 0;
                desc.rot[3] = 0;
                desc.w40 = -1;
                desc.w44 = -1;
                desc.w48 = -1;
                desc.w4c = -1;
                desc.w50 = 0;
                desc.flags |= 2;
                desc.effect_id = 0x95;
                desc.w58 = -1;
                desc.w5c = 0;
                desc.w60 = 0;
                desc.effect_id = 0x28;

                base = gate->pos;
                tbl_idx = G10_U16_SHIFT_R4((gate->gate_state_1 + 1) * 0x5555);
                dx = g10_fx_mul_round(G10_SinCosTableDat[tbl_idx * 2 + 1], 0x2333);
                dz = g10_fx_mul_round(G10_SinCosTableDat[tbl_idx * 2], 0x2333);
                vec3_set(&pos, base.x + dx, base.y + 8192, base.z + dz);
                desc.pos = pos;
                scale.x = scale_x;
                scale.y = scale_y;
                scale.z = scale_z;
                desc.scale = scale;
                desc.rot[2] = angle;
                G10_ProjSpawnObject(&desc, 0, 0);
                gate->gate_state_1++;
            }
            G10_StageTrapUpdateBeam(gate->model_ctrl);
        } else if ((gate->gate_flags & 2) == 0) {
            sound_pos = gate->pos;
            G10_StagePlayPosSfx(4, 8, &sound_pos);
            gate->gate_flags |= 2;
        }
    }
    G10_StageObjPostTick(gate);
}

// FUN_0209b6bc - readable. matched: src/arm9/FUN_0209b6bc.c
/* Handle stage gate events: sync activation packet (1), open animation and lift (0), reset (2), and close FX (3). */
#include <psz_ui_v7.h>

void StageGateObj_HandleEvent(StageGateObj *gate, s32 event_id)
{
    if (event_id == 1) {
        StageGateKey gate_key;
        StageGatePacket sync_pkt;

        if (StageScene_IsAltMode() || UIV7_ENUM_BIT(*gate->state_flags, 1) || (gate->gate_flags & STAGE_GATE_STATE_SYNCED))
            return;
        FieldObj_BuildKey(&gate_key, gate);
        StageGatePacket_Build(&sync_pkt, &gate_key, 0);
        NetTransport_Send(&sync_pkt);
        gate->gate_flags |= STAGE_GATE_STATE_SYNCED;
    } else if (event_id == 0) {
        VecFx32 gate_pos;

        if (gate->config->gate_style == 1)
            FieldObj_PlayDefaultAnim(gate);
        else
            FieldObj_PlayNamedAnim(gate, g_StageGateOpenAnim);
        gate_pos = gate->position;
        if (!StageScene_IsAltMode()) {
            gate_pos.y = gate->base_height + STAGE_GATE_LIFT_NORMAL;
            FieldObj_SetPosition(gate, &gate_pos);
            gate->cur_pos = gate_pos;
            FieldObj_SetTransform(gate, &gate_pos, gate->yaw);
            gate->cur_height = gate_pos.y;
            if (gate->config->gate_style == 1) {
                VecFx32 alt_se_pos = gate->position;
                Sound_PlaySe3D(STAGE_GATE_SE_GROUP, STAGE_GATE_SE_ALT, &alt_se_pos);
            } else {
                VecFx32 norm_se_pos = gate->position;
                Sound_PlaySe3D(STAGE_GATE_SE_GROUP, STAGE_GATE_SE_NORMAL, &norm_se_pos);
            }
        } else {
            gate_pos.y = gate->base_height + STAGE_GATE_LIFT_ALT;
            FieldObj_SetPosition(gate, &gate_pos);
            gate->cur_pos = gate_pos;
            FieldObj_SetTransform(gate, &gate_pos, gate->yaw);
            gate->cur_height = gate_pos.y;
        }
    } else if (event_id == 2) {
        gate->timer = 0;
        if (!FieldPred_Evaluate(gate->pred_c))
            FieldPred_Configure(gate->pred_c, 1, 0);
    } else if (event_id == 3) {
        if (!StageScene_IsAltMode())
            StageGate_TriggerCloseFx(gate);
    }
}

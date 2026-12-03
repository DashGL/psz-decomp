// FUN_0209f834 - readable. matched: src/arm9/FUN_0209f834.c
/* Handle stage switch events: hide/show idle FX (0/1) and send activation packet + arm predicate (2). */
#include <psz_ui_v7.h>

void StageSwitchFxObj_HandleEvent(StageSwitchFxObj *sw, s32 event_id)
{
    StageSwitchPacketBuf pkt_buf;
    NpcSpawnFxHandle *fx_obj;

    switch (event_id) {
    case 0:
        fx_obj = sw->idle_fx;
        if (fx_obj)
            fx_obj->flags &= ~1u;
        break;
    case 1:
        fx_obj = sw->idle_fx;
        if (fx_obj)
            fx_obj->flags |= 1u;
        break;
    case 2:
        if (sw->active_state) {
            FieldObj_BuildKey(&pkt_buf, sw);
            pkt_buf.pkt_head[0] = 1;
            pkt_buf.pkt_head[1] = 0;
            pkt_buf.pkt_head[2] = 0;
            pkt_buf.pkt_head[3] = 0;
            pkt_buf.pkt_k0 = pkt_buf.key_b0;
            pkt_buf.pkt_k1 = pkt_buf.key_b1;
            pkt_buf.pkt_k2 = pkt_buf.key_b2;
            pkt_buf.pkt_k3 = pkt_buf.key_b3;
            pkt_buf.pkt_tail[0] = 0;
            pkt_buf.pkt_tail[1] = 0;
            pkt_buf.pkt_tail[2] = 0;
            pkt_buf.pkt_tail[3] = 0;
            pkt_buf.pkt_head[2] = 5;
            pkt_buf.pkt_head[3] = 0xd;
            pkt_buf.pkt_head[0] = 3;
            NetTransport_Send(pkt_buf.pkt_head);
            if (!FieldPred_Evaluate(sw->pred_c))
                FieldPred_Configure(sw->pred_c, 1, 0);
        }
        break;
    }
}

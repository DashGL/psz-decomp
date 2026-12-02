// FUN_02081c3c - readable. matched: src/arm9/FUN_02081c3c.c
/* Increment a stage switch's hit counter and broadcast a completion packet when its threshold is met. */
#include <psz_gameplay_v5.h>

void StageSwitchObj_IncrementAndTrigger(StageSwitchObj *sw)
{
    StageSwitchPacket pkt;
    s32 target_hits;

    if (!GP5_ENUM_BOOL(*sw->flag_ptr & GIMMICK_FLAG_ALT) && !(sw->runtime_flags & GIMMICK_FLAG_TRIGGERED)) {
        ++sw->hit_count;
        target_hits = sw->cfg->target_count;
        if (target_hits && sw->hit_count >= target_hits) {
            FieldObj_BuildNetId(&pkt, sw);
            pkt.pkt_type = 1;
            pkt.sub_type = 0;
            pkt.group_id = 0;
            pkt.event_code = 0;
            pkt.copy_id[0] = pkt.raw_id[0];
            pkt.copy_id[1] = pkt.raw_id[1];
            pkt.copy_id[2] = pkt.raw_id[2];
            pkt.copy_id_idx = pkt.raw_id_idx;
            pkt.payload[0] = 0;
            pkt.payload[1] = 0;
            pkt.payload[2] = 0;
            pkt.payload[3] = 0;
            pkt.group_id = 5;
            pkt.event_code = 3;
            pkt.pkt_type = 3;
            NetTransport_SendPacket(&pkt.pkt_type);
            sw->runtime_flags |= GIMMICK_FLAG_TRIGGERED;
            if (sw->trigger_out)
                FieldGimmick_TriggerOutput(sw->trigger_out, 1, 0);
        }
    }
}

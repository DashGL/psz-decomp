// FUN_02093908 - readable. matched: src/arm9/FUN_02093908.c
/* Increment a stage trigger's hit counter, broadcast its completion packet at threshold, and notify its switch. */
#include <psz_ui_v6.h>

void StageTrigger_StepCounterAndNotify(StageTriggerObj *trigger)
{
    StageTriggerPktBuf pkt_buf;

    if (!UIV6_ENUM_BIT(*trigger->state_flags, STAGE_TRIG_FLAG_LOCKED) &&
        !(trigger->notify_flags & STAGE_TRIG_FLAG_NOTIFIED)) {
        ++trigger->hit_count;
        if (trigger->hit_count >= trigger->hit_threshold) {
            UiV6_StageObjWriteGuid(pkt_buf.guid, trigger);
            pkt_buf.pkt_type = 1;
            pkt_buf.reserved_5 = 0;
            pkt_buf.pkt_cat = 0;
            pkt_buf.pkt_cmd = 0;
            pkt_buf.payload_guid[0] = pkt_buf.guid[0];
            pkt_buf.payload_guid[1] = pkt_buf.guid[1];
            pkt_buf.payload_guid[2] = pkt_buf.guid[2];
            pkt_buf.payload_guid[3] = pkt_buf.guid_hi;
            pkt_buf.payload_extra[0] = 0;
            pkt_buf.payload_extra[1] = 0;
            pkt_buf.payload_extra[2] = 0;
            pkt_buf.payload_extra[3] = 0;
            pkt_buf.pkt_cat = STAGE_TRIG_PKT_CAT;
            pkt_buf.pkt_cmd = STAGE_TRIG_PKT_CMD;
            pkt_buf.pkt_type = STAGE_TRIG_PKT_TYPE;
            UiV6_NetBroadcastPkt(&pkt_buf.pkt_type);
            trigger->notify_flags |= STAGE_TRIG_FLAG_NOTIFIED;
            UiV6_StageSwitchSetState(trigger->switch_ctrl, 1, 0);
        }
    }
}

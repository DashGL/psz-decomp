// FUN_02076990 - readable. matched: src/arm9/FUN_02076990.c
/* Decrement an idle field gimmick's countdown and broadcast its activation packet at zero. */
#include <psz_gameplay_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void FieldGimmick_CountdownTrigger(FieldGimmickObj *gimmick)
{
    bool already_triggered = Gp5_CheckFlagBit0(gimmick->flag_ptr);

    if (already_triggered)
        return;
    if (gimmick->runtime_flags & GIMMICK_FLAG_BUSY_MASK)
        return;
    gimmick->countdown = gimmick->countdown - 1;
    if (gimmick->countdown == 0) {
        GimmickNetId obj_id;
        GimmickTriggerPacket pkt;

        FieldObj_BuildNetId(&obj_id, gimmick);
        pkt.packet_type = 1;
        pkt.sub_type = 0;
        pkt.group_id = 0;
        pkt.event_code = 0;
        pkt.net_id.area = obj_id.area;
        pkt.net_id.room = obj_id.room;
        pkt.net_id.kind = obj_id.kind;
        pkt.net_id.index = obj_id.index;
        pkt.payload[0] = 0;
        pkt.payload[1] = 0;
        pkt.payload[2] = 0;
        pkt.payload[3] = 0;
        pkt.group_id = 5;
        pkt.event_code = 1;
        pkt.packet_type = 3;
        NetTransport_SendPacket(&pkt);
        gimmick->runtime_flags |= GIMMICK_FLAG_TRIGGERED;
        FieldGimmick_TriggerOutput(gimmick->trigger_out, 1, 0);
    }
}

#ifdef __cplusplus
}
#endif

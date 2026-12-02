// FUN_02030808 - readable. matched: src/arm9/FUN_02030808.c
/* Pack and transmit a stage trigger network packet with current area ID, slot values, and flags. */
#include <psz_stage_v5.h>

void StageNet_SendTriggerPacketV5(s16 **slot_table, s32 enabled, s32 extra_flag)
{
    StageTriggerPktV5 pkt;
    s8 *area_bytes;
    s32 slot_idx;

    pkt.cmd = STAGE_PKT_CMD_INIT;
    pkt.sub = 0;
    pkt.cat = 0;
    pkt.kind = 0;
    NetPkt_InitAreaIdV5(pkt.area_id);
    pkt.enabled_flag = 1;
    pkt.extra_flags = 0;
    pkt.reserved_a = 0;
    pkt.reserved_b = 0;
    pkt.cat = STAGE_PKT_CAT_STAGE;
    pkt.kind = STAGE_PKT_KIND_STATE;
    pkt.cmd = STAGE_PKT_CMD_TRIGGER;

    for (slot_idx = 0; slot_idx < STAGE_PKT_SLOT_COUNT; slot_idx++)
        pkt.slots[slot_idx] = STAGE_V5_HANDLE_NONE;

    area_bytes = g_StageAreaMgrV5->area_id;
    pkt.area_id[0] = area_bytes[0];
    pkt.area_id[1] = area_bytes[1];
    pkt.area_id[2] = area_bytes[2];
    pkt.area_id[3] = area_bytes[3];

    for (slot_idx = 0; slot_idx < STAGE_PKT_SLOT_COUNT; slot_idx++)
        pkt.slots[slot_idx] = (*slot_table)[slot_idx];

    pkt.enabled_flag = STAGE_V5_BOOL_U8(enabled);
    if (extra_flag)
        pkt.extra_flags |= 1;
    NetPkt_SendV5(&pkt);
}

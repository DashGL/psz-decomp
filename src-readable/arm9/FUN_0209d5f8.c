// FUN_0209d5f8 - readable. matched: src/arm9/FUN_0209d5f8.c
/* Populate a 12-byte switch network sync packet (group 5, sub-opcode 8). */
#include <psz_world_fx.h>

void StageSwitchObj_BuildSyncPacket(StageNetSyncPacket *out_pkt, const StageObjNetId *net_id, s32 action_arg)
{
    out_pkt->kind = STAGE_SYNC_PKT_KIND_INIT;
    out_pkt->reserved_1 = 0;
    out_pkt->group_id = 0;
    out_pkt->sub_opcode = 0;
    out_pkt->net_id[0] = net_id->id_bytes[0];
    out_pkt->net_id[1] = net_id->id_bytes[1];
    out_pkt->net_id[2] = net_id->id_bytes[2];
    out_pkt->net_id_hi = net_id->id_hi;
    out_pkt->action_arg = action_arg;
    out_pkt->pad_bytes[0] = 0;
    out_pkt->pad_bytes[1] = 0;
    out_pkt->pad_bytes[2] = 0;
    out_pkt->group_id = STAGE_SYNC_PKT_GROUP;
    out_pkt->sub_opcode = STAGE_SYNC_PKT_SUB_SWITCH;
    out_pkt->kind = STAGE_SYNC_PKT_KIND_READY;
}

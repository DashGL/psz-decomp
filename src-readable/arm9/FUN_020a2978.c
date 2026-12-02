// FUN_020a2978 - readable. matched: src/arm9/FUN_020a2978.c
/* Populate a 12-byte stage switch network sync packet (group 5, sub-opcode 12). */
#include <psz_hud_sys.h>

void StageNetSync_BuildSwitchPkt(StageSwitchSyncPkt *out_pkt, const StageSwitchNetKey *net_key, s8 switch_arg, int action_code)
{
    out_pkt->pkt_kind = STAGE_SWITCH_PKT_KIND_INIT;
    out_pkt->reserved_01 = 0;
    out_pkt->group_id = 0;
    out_pkt->sub_opcode = 0;
    out_pkt->key_bytes[0] = net_key->key_bytes[0];
    out_pkt->key_bytes[1] = net_key->key_bytes[1];
    out_pkt->key_bytes[2] = net_key->key_bytes[2];
    out_pkt->key_hi = net_key->key_hi;
    out_pkt->switch_arg = switch_arg;
    out_pkt->action_code = action_code;
    out_pkt->pad_0a = 0;
    out_pkt->pad_0b = 0;
    out_pkt->group_id = STAGE_SWITCH_PKT_GROUP;
    out_pkt->sub_opcode = STAGE_SWITCH_PKT_SUB_SWITCH;
    out_pkt->pkt_kind = STAGE_SWITCH_PKT_KIND_READY;
}

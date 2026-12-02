// FUN_0204e4e0 - readable. matched: src/arm9/FUN_0204e4e0.c
/* Initialize a 12-byte battle action network packet with default fields and header. */
#include <psz_stage_v2.h>

BattleActionPkt *BattlePkt_InitAction(BattleActionPkt *pkt)
{
    StageNetPkt_ZeroHeader(&pkt->hdr);
    pkt->actor_id = -1;
    pkt->sub_cmd = 0;
    pkt->arg_val = 0;
    pkt->reserved = 0;
    pkt->param_a = 0;
    pkt->param_b = 0;
    StageNetPkt_SetHeader(&pkt->hdr, BATTLE_PKT_ACTION_TYPE, BATTLE_PKT_ACTION_SUBTYPE, STAGE_NET_PKT_BYTES);
    return pkt;
}

// FUN_0204e6a4 - readable. matched: src/arm9/FUN_0204e6a4.c
/* Build and transmit a 12-byte battle action packet with sub-command 2. */
#include <psz_stage_v2.h>

void BattlePkt_SendAction(u32 actor_id, u32 arg_val)
{
    BattleActionPkt pkt;
    BattlePkt_InitAction(&pkt);
    pkt.actor_id = actor_id;
    pkt.sub_cmd = BATTLE_PKT_ACTION_SUBCMD;
    pkt.arg_val = arg_val;
    NetTransport_SendPacket(&pkt);
}

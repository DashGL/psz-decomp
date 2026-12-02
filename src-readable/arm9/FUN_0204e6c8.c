// FUN_0204e6c8 - readable. matched: src/arm9/FUN_0204e6c8.c
/* Build and transmit a 12-byte battle status timer packet (default duration 60 frames). */
#include <psz_stage_v2.h>

void BattlePkt_SendStatusTimer(u32 target_id, u32 duration_frames)
{
    BattleStatusTimerPkt pkt;
    StageNetPkt_ZeroHeader(&pkt.hdr);
    pkt.target_id = STAGE_V2_SENTINEL_NONE;
    pkt.duration = 0;
    StageNetPkt_SetHeader(&pkt.hdr, BATTLE_PKT_STATUS_TYPE, BATTLE_PKT_STATUS_SUBTYPE, STAGE_NET_PKT_BYTES);
    if (!duration_frames)
        duration_frames = BATTLE_PKT_STATUS_DEF_DUR;
    pkt.duration = duration_frames;
    pkt.target_id = target_id;
    NetTransport_SendPacket(&pkt);
}

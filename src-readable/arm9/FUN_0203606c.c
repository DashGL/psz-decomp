// FUN_0203606c - readable. matched: src/arm9/FUN_0203606c.c
/* Initialize a 12-byte stage sync packet header and default sentinel payload fields. */
#include <psz_stage_v2.h>

StageNetSyncPkt *StageNetPkt_InitSync(StageNetSyncPkt *pkt)
{
    StageNetPkt_ZeroHeader(&pkt->hdr);
    StageNetPkt_SetHeader(&pkt->hdr, STAGE_NET_SYNC_TYPE, STAGE_NET_SYNC_SUBTYPE, STAGE_NET_PKT_BYTES);
    pkt->target_id = STAGE_V2_SENTINEL_NONE;
    pkt->slot_a = -1;
    pkt->slot_b = -1;
    pkt->flags_a = 0;
    pkt->flags_b = 0;
    return pkt;
}

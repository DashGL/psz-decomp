// FUN_020787c0 - readable. matched: src/arm9/FUN_020787c0.c
/* Initialize a quest sync packet header and embedded descriptor, then stamp final type 6/7. */
#include <psz_gameplay_v2.h>

QuestSyncPacket *QuestSyncPacket_Init(QuestSyncPacket *pkt)
{
    pkt->pkt_type = QUEST_SYNC_PKT_INIT_TYPE;
    pkt->_pad01 = 0;
    pkt->pkt_subtype = 0;
    pkt->pkt_flags = 0;
    Gp2_QuestSyncInitDesc(pkt->desc_body);
    pkt->status_a = 0;
    pkt->slot_id = -1;
    pkt->status_b = 0;
    pkt->status_c = 0;
    pkt->pkt_subtype = QUEST_SYNC_PKT_SUBTYPE;
    pkt->pkt_flags = 0;
    pkt->pkt_type = QUEST_SYNC_PKT_FINAL_TYPE;
    return pkt;
}

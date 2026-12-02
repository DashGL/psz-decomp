// FUN_02051948 - readable. matched: src/arm9/FUN_02051948.c
/* Initialize a combat batch packet header from the entry count and extra payload byte length. */
#include <psz_gameplay_v2.h>

void CombatPacket_InitBatchHeader(CombatBatchPacket *pkt, s32 entry_count, s32 extra_bytes)
{
    s32 word_count = GP2_PACKET_SIZE_WORDS(entry_count, extra_bytes);
    pkt->pkt_type = COMBAT_PKT_TYPE_BATCH;
    pkt->pkt_subtype = COMBAT_PKT_SUBTYPE_BATCH;
    pkt->size_words = word_count;
    pkt->target_a = -1;
    pkt->target_b = -1;
    pkt->entry_count = entry_count;
    pkt->flags = 0;
    pkt->payload_tag = 0;
}

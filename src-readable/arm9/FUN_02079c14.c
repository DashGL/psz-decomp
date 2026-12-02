// FUN_02079c14 - readable. matched: src/arm9/FUN_02079c14.c
/* Initialize a 12-byte quest network packet header from a 4-byte source payload and argument. */
#include <psz_quest_data.h>

void QuestPacket_InitHeader(QuestPacketHeader *pkt, QuestPacketSrc *src, u32 arg_byte)
{
    pkt->type = QUEST_PACKET_TYPE_INIT;
    pkt->_pad01 = 0;
    pkt->subtype = 0;
    pkt->version = 0;
    pkt->payload_a = src->byte0;
    pkt->payload_b = src->byte1;
    pkt->payload_c = src->byte2;
    pkt->payload_d = src->byte3;
    pkt->reserved_flags = 0;
    pkt->target_slot = -1;
    pkt->arg_byte = arg_byte;
    pkt->subtype = QUEST_PACKET_SUBTYPE;
    pkt->version = QUEST_PACKET_VERSION;
    pkt->type = QUEST_PACKET_TYPE_READY;
}

// FUN_020d6a10 - readable. matched: src/arm9/FUN_020d6a10.c
/* Initialize a QR2 outgoing packet header with its type byte and 4-byte instance key. */
#include "psz_upper_v3.h"

void Qr2_InitPacketHeader(Qr2PacketBuffer *pkt, u32 packet_type, const u8 *instance_key)
{
    pkt->bytes[0] = packet_type;
    pkt->bytes[1] = instance_key[0];
    pkt->bytes[2] = instance_key[1];
    pkt->bytes[3] = instance_key[2];
    pkt->bytes[4] = instance_key[3];
    pkt->length = QR2_PACKET_HEADER_LEN;
}

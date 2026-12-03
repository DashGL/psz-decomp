// FUN_020d4aa4 - readable. matched: src/arm9/FUN_020d4aa4.c
/* Stamp the GT2 packet magic byte at offset 2 and transmit the packet buffer. */
#include "psz_upper_v1.h"

s32 Gti2_SendTaggedPacket(void *conn, char *packet, u32 length)
{
    packet[2] = GTI2_TAGGED_PACKET_MAGIC;
    return Gti2_SocketSendRaw(conn, packet, length);
}

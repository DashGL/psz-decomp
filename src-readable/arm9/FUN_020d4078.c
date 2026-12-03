// FUN_020d4078 - readable. matched: src/arm9/FUN_020d4078.c
/* Send an unreliable GT2 packet by forwarding to the tagged packet transmitter. */
#include "psz_upper_v1.h"

s32 Gti2_SendUnreliablePacket(void *conn, char *packet, u32 length)
{
    return Gti2_SendTaggedPacket(conn, packet, length);
}

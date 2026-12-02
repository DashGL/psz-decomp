// FUN_020ba9cc - readable. matched: src/arm9/FUN_020ba9cc.c
/* Write a length-prefixed network packet (word_count * 4 bytes) into the ring buffer. */
#include <psz_engine_v2.h>

s32 NetRing_WritePacket(void *ring, const NetPacketHeader *pkt)
{
    return NetRing_WriteRaw(ring, pkt, pkt->word_count * 4);
}

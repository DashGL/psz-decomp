// FUN_02036094 - readable. matched: src/arm9/FUN_02036094.c
/* Initialize a 4-byte stage network packet header with version 1 and zeroed flags. */
#include <psz_stage_col.h>

void StageNetPacket_InitHeader(StageNetPacketHeader *pkt_hdr)
{
    pkt_hdr->version = 1;
    pkt_hdr->flags = 0;
    pkt_hdr->subtype = 0;
    pkt_hdr->reserved = 0;
}

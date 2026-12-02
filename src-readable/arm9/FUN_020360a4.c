// FUN_020360a4 - readable. matched: src/arm9/FUN_020360a4.c
/* Populate a network packet header's type, subtype, and 32-bit word count. */
#include <psz_stage_v2.h>

StageNetPktHeader *StageNetPkt_SetHeader(StageNetPktHeader *hdr, s32 pkt_type, s32 pkt_subtype, s32 byte_size)
{
    hdr->pkt_type = pkt_type;
    hdr->pkt_subtype = pkt_subtype;
    hdr->word_count = byte_size / 4;
    return hdr;
}

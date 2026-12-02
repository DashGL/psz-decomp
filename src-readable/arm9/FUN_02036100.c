// FUN_02036100 - readable. matched: src/arm9/FUN_02036100.c
/* Copy a 12-byte stage network packet (two 32-bit words and four trailing bytes). */
#include <psz_stage_v2.h>

StageNetWordPkt *StageNetPkt_Copy12(StageNetWordPkt *out_pkt, const StageNetWordPkt *in_pkt)
{
    out_pkt->word0 = in_pkt->word0;
    out_pkt->word1 = in_pkt->word1;
    out_pkt->tail[0] = in_pkt->tail[0];
    out_pkt->tail[1] = in_pkt->tail[1];
    out_pkt->tail[2] = in_pkt->tail[2];
    out_pkt->tail[3] = in_pkt->tail[3];
    return out_pkt;
}

// FUN_020bd3a0 - readable. matched: src/arm9/FUN_020bd3a0.c
/* Send a reliable packet over DWC to every connected remote peer and tally transmitted bytes. */
#include <psz_engine_v4.h>

void DwcSession_SendReliableAll(DwcSession *session, NetPacketHdr *packet)
{
    s32 byte_len = packet->word_len * 4;
    s32 aid;

    session->tx_bytes += byte_len;
    for (aid = 0; aid < NET_MAX_PEERS; aid++)
        if (aid != session->local_aid && session->peer_connected[aid] == 1)
            DWC_SendReliable(ENG4_BYTE_TO_U8(aid), packet, byte_len);
}

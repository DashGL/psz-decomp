// FUN_020bd76c - readable. matched: src/arm9/FUN_020bd76c.c
/* Parse and deliver a batch of word-framed packets received from a remote DWC peer. */
#include <psz_engine_v4.h>

void DwcSession_ProcessRecvBuffer(DwcSession *session, s32 aid, u8 *buf, s32 len)
{
    session->peer_timeout[aid] = 0;
    while (len > 0) {
        NetPacketHdr *pkt = ENG4_TO_PTR(buf);
        s32 pkt_bytes = pkt->word_len << 2;
        s32 cat = pkt->category;

        if (pkt_bytes <= 0 || pkt_bytes > len || cat >= DWC_PACKET_CAT_MAX) {
            DwcSession_DropPeer(session, aid);
            break;
        }
        buf += pkt_bytes;
        len -= pkt_bytes;
        if (aid != pkt->sender_aid)
            break;
        pkt->sender_aid = ENG4_BYTE_TO_S8(aid);
        if (!pkt->category && pkt->subtype == DWC_PACKET_SUB_CONTROL)
            DwcSession_HandleControlPkt(session, pkt);
        NetSessionBase_DeliverPacket(session, pkt);
    }
}

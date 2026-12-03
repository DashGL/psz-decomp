// FUN_0202235c - readable. matched: src/arm9/FUN_0202235c.c
/* Build a TCP pseudo-header and header, checksum the segment, transmit via IPv4, and bump snd_nxt. */
#include "psz_nns_arm_v4.h"

void CPSi_TransmitTcpSegment(const void *payload_buf, u32 payload_len, CpsSoc4 *soc, u32 tcp_flags, s32 opt_flag)
{
    u8 *tcp_hdr;
    u32 hdr_bytes, csum_acc;

    if (!soc->state)
        return;
    if (NNS4_U32(g_OsThreadInfo4Unk.current) == NNS4_U32(g_CpsTxThread4))
        tcp_hdr = g_CpsTxScratchHdr;
    else
        tcp_hdr = soc->sndbuf_data + 34;
    hdr_bytes = (tcp_flags & CPS_TCP_FLAG_SYN) ? CPS_TCP_HDR_SYN_LEN : CPS_TCP_HDR_BASE_LEN;
    NNS4_NEG_U16(tcp_hdr, 12) = NNS4_SWAP16_U(g_CpsState4Unk.my_ip >> 16);
    NNS4_NEG_U16(tcp_hdr, 10) = NNS4_SWAP16_U(g_CpsState4Unk.my_ip);
    NNS4_NEG_U16(tcp_hdr, 8) = NNS4_SWAP16_U(soc->remote_ip >> 16);
    NNS4_NEG_U16(tcp_hdr, 6) = NNS4_SWAP16_U(soc->remote_ip);
    NNS4_NEG_U16(tcp_hdr, 4) = CPS_TCP_PROTO_BE;
    NNS4_NEG_U16(tcp_hdr, 2) = NNS4_SWAP16_U(hdr_bytes + payload_len);
    NNS4_POS_U16(tcp_hdr, 0) = NNS4_SWAP16_U(soc->local_port);
    NNS4_POS_U16(tcp_hdr, 2) = NNS4_SWAP16_U(soc->remote_port);
    NNS4_POS_U16(tcp_hdr, 4) = NNS4_SWAP16_U(soc->snd_nxt >> 16);
    NNS4_POS_U16(tcp_hdr, 6) = NNS4_SWAP16_U(soc->snd_nxt);
    NNS4_POS_U16(tcp_hdr, 8) = NNS4_SWAP16_U(soc->rcv_nxt >> 16);
    NNS4_POS_U16(tcp_hdr, 10) = NNS4_SWAP16_U(soc->rcv_nxt);
    tcp_hdr[12] = (hdr_bytes >> 2) << 4;
    tcp_hdr[13] = tcp_flags;
    NNS4_POS_U16(tcp_hdr, 14) = NNS4_SWAP16_U(soc->rcvbuf_size - soc->rcvbuf_len);
    NNS4_POS_U16(tcp_hdr, 16) = 0;
    NNS4_POS_U16(tcp_hdr, 18) = 0;
    if (tcp_flags & CPS_TCP_FLAG_SYN) {
        NNS4_POS_U16(tcp_hdr, 20) = NNS4_SWAP16_U(NNS4_CPS_TCP_SYN_MSS_OPT(g_CpsState4Unk.mss_limit) >> 16);
        NNS4_POS_U16(tcp_hdr, 22) = NNS4_SWAP16_U(NNS4_CPS_TCP_SYN_MSS_OPT(g_CpsState4Unk.mss_limit));
    }
    csum_acc = CPSi_CalcChecksum4(tcp_hdr - CPS_TCP_PSEUDO_HDR_LEN, hdr_bytes + CPS_TCP_PSEUDO_HDR_LEN, 0);
    csum_acc = CPSi_CalcChecksum4(payload_buf, payload_len, csum_acc);
    {
        u16 csum_final = CPSi_FinalizeChecksum4(NNS4_U16(csum_acc));

        NNS4_POS_U16(tcp_hdr, 16) = NNS4_SWAP16_U(csum_final);
    }
    CPSi_SendIpv4Packet(tcp_hdr, hdr_bytes, payload_buf, payload_len, soc->remote_ip, CPS_IPV4_PROTO_TCP);
    soc->snd_nxt += payload_len;
    if (tcp_flags & CPS_TCP_FLAG_SYN_FIN_MASK)
        soc->snd_nxt++;
}

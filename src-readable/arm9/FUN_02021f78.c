// FUN_02021f78 - readable. matched: src/arm9/FUN_02021f78.c
/* Populate the IPv4 header and fragment a two-part payload into 1480-byte IPv4 chunks. */
#include "psz_nns_arm_v4.h"

void CPSi_SendIpv4Packet(u8 *payload_buf, u32 first_len, const u8 *second_buf, u32 second_len, u32 dst_ip, u8 protocol)
{
    u16 frag_off = 0;
    u16 pkt_id;
    u32 tail_part;
    u8 *chunk_ptr;

    NNS4_NEG_U8(payload_buf, 20) = CPS_IPV4_VER_IHL_20;
    NNS4_NEG_U8(payload_buf, 19) = 0;
    g_CpsState4.ip_id_counter = NNS4_U16(g_CpsState4.ip_id_counter + 1);
    pkt_id = g_CpsState4.ip_id_counter;
    NNS4_NEG_U16(payload_buf, 16) = NNS4_SWAP16_S(pkt_id);
    NNS4_NEG_U8(payload_buf, 12) = CPS_IPV4_DEFAULT_TTL;
    NNS4_NEG_U8(payload_buf, 11) = protocol;
    NNS4_NEG_U16(payload_buf, 8) = NNS4_SWAP16_S(NNS4_HI16(g_CpsState4.my_ip));
    NNS4_NEG_U16(payload_buf, 6) = NNS4_SWAP16_S(NNS4_LO16(g_CpsState4.my_ip));
    NNS4_NEG_U16(payload_buf, 4) = NNS4_SWAP16_S(NNS4_HI16(dst_ip));
    NNS4_NEG_U16(payload_buf, 2) = NNS4_SWAP16_S(NNS4_LO16(dst_ip));

    if (first_len > CPS_IPV4_MAX_PAYLOAD) {
        chunk_ptr = payload_buf;
        while (first_len > CPS_IPV4_MAX_PAYLOAD) {
            CPSi_SendIpv4Fragment(payload_buf, 0, chunk_ptr, CPS_IPV4_MAX_PAYLOAD, dst_ip, frag_off | CPS_IPV4_FRAG_MORE_BIT);
            chunk_ptr += CPS_IPV4_MAX_PAYLOAD;
            first_len -= CPS_IPV4_MAX_PAYLOAD;
            frag_off = NNS4_U16(frag_off + CPS_IPV4_FRAG_UNIT_1480);
        }
        if (first_len) {
            if (second_len)
                CPSi_SendIpv4Fragment(payload_buf, 0, chunk_ptr, first_len, dst_ip, frag_off | CPS_IPV4_FRAG_MORE_BIT);
            else
                CPSi_SendIpv4Fragment(payload_buf, 0, chunk_ptr, first_len, dst_ip, frag_off);
            frag_off = NNS4_U16(frag_off + (first_len >> 3));
            first_len = 0;
        }
    }
    if (first_len + second_len > CPS_IPV4_MAX_PAYLOAD) {
        do {
            tail_part = CPS_IPV4_MAX_PAYLOAD - first_len;
            CPSi_SendIpv4Fragment(payload_buf, first_len, second_buf, tail_part, dst_ip, frag_off | CPS_IPV4_FRAG_MORE_BIT);
            second_len -= tail_part;
            second_buf += tail_part;
            frag_off = NNS4_U16(frag_off + CPS_IPV4_FRAG_UNIT_1480);
            first_len = 0;
        } while (second_len > CPS_IPV4_MAX_PAYLOAD);
    }
    if (first_len + second_len)
        CPSi_SendIpv4Fragment(payload_buf, first_len, second_buf, second_len, dst_ip, frag_off);
}

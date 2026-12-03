// FUN_02021e50 - readable. matched: src/arm9/FUN_02021e50.c
/* Finalize an IPv4 fragment header, transmit via Ethernet, and loop back local/multicast packets. */
#include "psz_nns_arm_v4.h"

void CPSi_SendIpv4Fragment(u8 *payload_buf, s32 first_len, const void *second_buf, s32 second_len, u32 dst_ip, u32 frag_field)
{
    u16 total_len = NNS4_U16(CPS_IPV4_HDR_LEN + first_len + second_len);
    u16 frag_u16 = NNS4_U16(frag_field);

    NNS4_NEG_U16(payload_buf, 18) = NNS4_SWAP16_U(total_len);
    NNS4_NEG_U16(payload_buf, 14) = NNS4_SWAP16_U(frag_u16);
    NNS4_NEG_U16(payload_buf, 10) = 0;
    {
        s32 hdr_csum = CPSi_CalcIpChecksum4(payload_buf - CPS_IPV4_HDR_LEN, CPS_IPV4_HDR_LEN);

        NNS4_NEG_U16(payload_buf, 10) = NNS4_SWAP16_S(hdr_csum);
    }
    if (dst_ip != CPS_IPV4_LOOPBACK_V4 && dst_ip != g_CpsState4.my_ip)
        CPSi_SendEthernetFrame(payload_buf - CPS_IPV4_HDR_LEN, first_len + CPS_IPV4_HDR_LEN, second_buf, second_len, dst_ip, CPS_ETH_TYPE_IPV4);
    if (dst_ip != CPS_IPV4_LOOPBACK_V4 && dst_ip != g_CpsState4.my_ip) {
        if (!CPSi_IsMulticastIp4(dst_ip))
            return;
    }
    MI_CpuCopy8(k_CpsSnapHeader, payload_buf - 28, CPS_ETH_SNAP_HDR_BYTES);
    {
        OSIntrMode irq_state = OS_DisableInterrupts();

        CPSi_PushRxRingFrame(g_CpsLocalMac, g_CpsLocalMac, payload_buf - 28, first_len + 28, second_buf, second_len);
        OS_RestoreInterrupts(irq_state);
    }
}

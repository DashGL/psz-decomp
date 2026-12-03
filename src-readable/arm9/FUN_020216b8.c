// FUN_020216b8 - readable. matched: src/arm9/FUN_020216b8.c
/* Validate an incoming LLC/SNAP IPv4 or ARP frame and append it to the CPS RX ring buffer. */
#include "psz_nns_arm_v4.h"

void CPSi_PushRxRingFrame(const void *src_mac, const void *dst_mac, const u8 *llc_payload, u32 payload_len, const void *extra_data, u32 extra_len)
{
    u32 total_len, next_pos;
    u16 stride;
    u8 *ring_init = NNS4_VOLATILE_PTR(u8, g_CpsState4.rx_buf_base);

    if (!ring_init || !NNS4_VOLATILE_U32(g_CpsState4.rx_buf_size))
        return;
    total_len = payload_len + extra_len;
    if (total_len < CPS_RX_RING_MIN_FRAME || total_len > CPS_RX_RING_MAX_FRAME)
        return;
    if (llc_payload[0] != k_CpsSnapHeader[0] || llc_payload[1] != k_CpsSnapHeader[1] ||
        llc_payload[2] != k_CpsSnapHeader[2] || llc_payload[6] != CPS_RX_RING_ETHERTYPE_HI)
        return;
    if (llc_payload[7] != CPS_RX_RING_ETHERTYPE_LO_IP && llc_payload[7] != CPS_RX_RING_ETHERTYPE_LO_ARP)
        return;
    stride = NNS4_U16(NNS4_ALIGN_DOWN_2(total_len + CPS_RX_RING_STRIDE_OVERHEAD));
    next_pos = g_CpsState4.rx_write_pos + stride;
    if (g_CpsState4.rx_write_pos < g_CpsState4.rx_read_pos && g_CpsState4.rx_read_pos <= next_pos)
        return;
    if (next_pos == NNS4_VOLATILE_U32(g_CpsState4.rx_buf_size)) {
        next_pos = 0;
        if (!g_CpsState4.rx_read_pos)
            return;
    } else if (next_pos > NNS4_VOLATILE_U32(g_CpsState4.rx_buf_size)) {
        next_pos = stride;
        if (g_CpsState4.rx_read_pos <= stride)
            return;
    }
    if (g_CpsState4.rx_write_pos + stride > NNS4_VOLATILE_U32(g_CpsState4.rx_buf_size)) {
        if (NNS4_VOLATILE_U32(g_CpsState4.rx_buf_size) - g_CpsState4.rx_write_pos >= CPS_RX_RING_LEN_FIELD_BYTES)
            NNS4_CPS_RX_RING_LEN_AT(ring_init, g_CpsState4.rx_write_pos) = 0;
        g_CpsState4.rx_write_pos = 0;
    }
    NNS4_CPS_RX_RING_LEN_AT(NNS4_VOLATILE_PTR(u8, g_CpsState4.rx_buf_base), g_CpsState4.rx_write_pos) = stride;
    MI_CpuCopy8(dst_mac, NNS4_VOLATILE_PTR(u8, g_CpsState4.rx_buf_base) + g_CpsState4.rx_write_pos + 2, CPS_ETH_MAC_BYTES);
    MI_CpuCopy8(src_mac, NNS4_VOLATILE_PTR(u8, g_CpsState4.rx_buf_base) + g_CpsState4.rx_write_pos + 8, CPS_ETH_MAC_BYTES);
    MI_CpuCopy8(llc_payload + 6, NNS4_VOLATILE_PTR(u8, g_CpsState4.rx_buf_base) + g_CpsState4.rx_write_pos + CPS_ETH_HDR_BYTES, payload_len - 6);
    if (extra_data && extra_len)
        MI_CpuCopy8(extra_data, NNS4_VOLATILE_PTR(u8, g_CpsState4.rx_buf_base) + g_CpsState4.rx_write_pos + 8 + payload_len, extra_len);
    g_CpsState4.rx_write_pos = next_pos;
}

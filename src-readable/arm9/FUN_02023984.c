// FUN_02023984 - readable. matched: src/arm9/FUN_02023984.c
/* Reassemble fragmented IPv4 datagrams in an 8-slot CPS fragment table, returning the complete packet or NULL. */
#include "psz_arm_tail_v1.h"

u8 *CPSi_ReassembleIpv4(u8 *ip, u32 *out_allocated)
{
    u32 ip_id, hdr_len;
    At1CpsFragSlot *free_slot = 0, *slot;
    u32 frag_off, frag_end, src_ip, frag_field, payload_len, idx, block_end;
    u8 *packet_buf;

    *out_allocated = 0;
    frag_field = AT1_CPS_BE16_S(AT1_U16_AT(ip, 6));
    if (!(frag_field & 0x3fff))
        return ip;

    hdr_len = (ip[0] & 15) * 4;
    src_ip = AT1_CPS_BE32_S16(ip, 12);
    ip_id = AT1_U16_AT(ip, 4);

    for (idx = 0, slot = g_CpsFragTable; idx < 8; idx++, slot++) {
        if (slot->frag_count && slot->src_ip == src_ip && slot->ip_id == ip_id)
            break;
        if (!slot->frag_count && !free_slot)
            free_slot = slot;
    }

    payload_len = AT1_U32(AT1_CPS_BE16_S(AT1_U16_AT(ip, 2))) - hdr_len;
    frag_off = frag_field & 0x1fff;
    frag_end = payload_len + frag_off * 8;

    if (idx == 8) {
        if (!free_slot || frag_end > 0x1000)
            return 0;
        slot = free_slot;
        packet_buf = AT1_CPS_RAW_ALLOC(hdr_len + CPS_FRAG_BUF_EXTRA_LEN);
        slot->buffer = packet_buf;
        if (!packet_buf)
            return 0;
        slot->src_ip = src_ip;
        slot->ip_id = AT1_U16(ip_id);
        slot->total_blocks = 0;
        slot->timestamp = AT1_CPS_TICK();
        slot->payload = slot->buffer + 14 + hdr_len;
        AT1_MI_CpuCopy8(ip, slot->buffer + 14, hdr_len);
    }

    if (slot->frag_count == 8 || frag_end > 0x1000) {
        slot->frag_count = 0;
        AT1_CPS_RAW_FREE(slot->buffer);
        return 0;
    }

    block_end = frag_off + ((payload_len + 7) >> 3);
    if (!(frag_field & 0x2000)) {
        slot->total_len = AT1_U16(frag_end);
        slot->total_blocks = AT1_U16(block_end);
    }

    slot->start[slot->frag_count] = AT1_U16(frag_off);
    slot->end[slot->frag_count] = AT1_U16(block_end);
    slot->frag_count++;

    AT1_MI_CpuCopy8(ip + hdr_len, slot->payload + frag_off * 8, payload_len);

    ip_id = slot->total_blocks;
    if (!ip_id)
        return 0;
    frag_end = 0;
    idx = 0;
    while (idx < slot->frag_count) {
        if (slot->start[idx] <= frag_end && frag_end < slot->end[idx]) {
            frag_end = slot->end[idx];
            idx = 0;
        } else
            idx++;
    }
    if (frag_end < ip_id)
        return 0;

    packet_buf = slot->buffer;
    AT1_U16_AT(packet_buf, 16) = AT1_CPS_BE16_S(AT1_U16(slot->total_len + (packet_buf[14] & 15) * 4));
    slot->frag_count = 0;
    *out_allocated = 1;
    return packet_buf + 14;
}

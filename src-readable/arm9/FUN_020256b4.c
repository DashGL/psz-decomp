// FUN_020256b4 - readable. matched: src/arm9/FUN_020256b4.c
/* Encode a DNS query packet, transmit it, and parse matching A/PTR/record answers until timeout. */
#define FA_SELF_020256B4
#include "psz_arm9_final_a.h"

int FaCps_DnsQuery(const u8 *domain_name, u32 query_type, int tx_id, void *out_buf, u32 out_capacity)
{
    u8 packet[60];
    int answer, label_count;
    u32 label_len, start_tick, question_count, rdata_len;
    u8 *label_slot, *cursor, *reply, *reply_end, *record;
    u8 byte_ch;

    FA_DNS_PKT_U16(packet, 0) = FA_SWAP16(tx_id);
    if (query_type != 32)
        FA_DNS_PKT_U16(packet, 2) = 1;
    else
        FA_DNS_PKT_U16(packet, 2) = 0x1001;
    FA_DNS_PKT_U16(packet, 4) = 0x100;
    FA_DNS_PKT_U16(packet, 6) = 0;
    FA_DNS_PKT_U16(packet, 8) = 0;
    FA_DNS_PKT_U16(packet, 10) = 0;

    label_slot = packet + 12;
    cursor = label_slot + 1;
    label_len = 0;
    label_count = 0;
    while (FA_NEZ(byte_ch = *domain_name++)) {
        if (byte_ch != '.') {
            if (cursor - packet >= 60)
                return -1;
            label_len++;
            label_count = label_len;
            *cursor++ = byte_ch;
        } else {
            *label_slot = label_count;
            label_slot = cursor++;
            label_len = 0;
            label_count = 0;
        }
    }
    *label_slot = label_len;
    cursor[0] = 0;
    cursor[1] = query_type >> 8;
    cursor[2] = query_type;
    cursor[3] = 0;
    cursor[4] = 1;

    FaCps_SocketSend(packet, cursor + 5 - packet);
    answer = 0;
    start_tick = FA_U32(FaOs_GetTick() >> 16);

    while (FA_CPS_LINK_CHECK_FN() && !answer && FA_INT(FA_U32(FaOs_GetTick() >> 16) - start_tick) < 15) {
        if (!FaCps_SocketHasData()) {
            FaCps_Yield();
            continue;
        }
        reply = FaCps_SocketPeek(&label_len);
        if (label_len > 12 && FA_SWAP16(FA_DNS_PKT_U16(reply, 0)) == tx_id) {
            if ((reply[3] & 15) == 3)
                answer = -1;
            else if (!(reply[3] & 15)) {
                reply_end = reply + label_len;
                question_count = FA_U16(reply[5] | (FA_U32(reply[4]) << 8));
                record = reply + 12;
                while (question_count--)
                    record = FaCps_DnsSkipName(record) + 4;
                while (record < reply_end) {
                    record = FaCps_DnsSkipName(record);
                    rdata_len = FA_BE16(record + 8);
                    if (FA_BE16(record) == query_type) {
                        if (query_type != 12) {
                            u8 *hi_pair = record + 6;
                            u8 *lo_pair = record + 8;
                            answer = (FA_U32(FA_U16((hi_pair[rdata_len] << 8) | (hi_pair + rdata_len)[1])) << 16)
                                     | FA_U16((lo_pair[rdata_len] << 8) | (lo_pair + rdata_len)[1]);
                        } else if (rdata_len > out_capacity)
                            answer = 2;
                        else {
                            MI_CpuCopy8(record + 10, out_buf, rdata_len);
                            answer = 1;
                        }
                        break;
                    }
                    record += rdata_len + 10;
                }
            }
        }
        FaCps_SocketConsume(label_len);
    }
    return answer;
}

// FUN_02025174 - readable. matched: src/arm9/FUN_02025174.c
/* Poll for a DHCP OFFER/ACK reply matching xid and our MAC address, parsing subnet/router/DNS/lease options. */
#include "psz_arm_tail_v1.h"

int CPSi_DhcpExchange(u32 xid, int attempt)
{
    int timeout = (attempt + 1) * 15;
    u32 start_tick = AT1_CPS_TICK();
    u32 pkt_len;
    u8 *packet, *cursor, *end_ptr;
    u32 offered_ip;
    int opt_code, outcome = 0;

    while (AT1_CPS_LINK_UP() && !outcome && AT1_INT(AT1_CPS_TICK() - start_tick) < timeout) {
        if (!CPSi_HasUdpPacket()) {
            CPSi_SleepTick();
            continue;
        }
        packet = CPSi_PeekUdpPacket(&pkt_len);
        if (pkt_len > 240 && packet[0] == 2 &&
            AT1_CPS_BE32_U16(packet, 4) == xid &&
            !CPSi_CompareMac(packet + 28, g_CpsMacAddrRaw)) {
            offered_ip = AT1_CPS_BE32_BYTES(packet + 16);
            outcome = 3;
            end_ptr = packet + pkt_len;
            cursor = packet + 236;
            if (*cursor++ == 99 && *cursor++ == 130 && *cursor++ == 83 && *cursor++ == 99) {
                while (cursor < end_ptr && (opt_code = *cursor++) != 255) {
                    if (!opt_code)
                        continue;
                    switch (opt_code) {
                    case 1:
                        AT1_CPS_RAW_WORD(28) = AT1_CPS_BE32_BYTES(cursor + 1);
                        break;
                    case 3:
                        AT1_CPS_RAW_WORD(44) = AT1_CPS_BE32_BYTES(cursor + 1);
                        break;
                    case 6:
                        if (cursor[0] < 8)
                            AT1_CPS_RAW_WORD(100) = 0;
                        else
                            AT1_CPS_RAW_WORD(100) = AT1_CPS_BE32_BYTES(cursor + 5);
                        AT1_CPS_RAW_WORD(96) = AT1_CPS_BE32_BYTES(cursor + 1);
                        break;
                    case 51:
                        AT1_CPS_RAW_WORD(76) = AT1_CPS_BE32_BYTES(cursor + 1);
                        break;
                    case 53:
                        switch (cursor[1]) {
                        case 2:
                            outcome = 1;
                            AT1_CPS_RAW_WORD(52) = offered_ip;
                            break;
                        case 5:
                            outcome = 2;
                            AT1_CPS_RAW_WORD(80) = offered_ip;
                            break;
                        }
                        break;
                    case 54:
                        AT1_CPS_RAW_WORD(32) = AT1_CPS_BE32_BYTES(cursor + 1);
                        break;
                    }
                    cursor += cursor[0] + 1;
                }
            }
        }
        CPSi_ConsumeUdpPacket(pkt_len);
    }
    return outcome;
}

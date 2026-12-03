// FUN_020d5360 - readable. matched: src/arm9/FUN_020d5360.c
/* Receive and process GameSpy Natify discovery probe responses, updating NAT restriction flags and port mappings. */
#include "psz_arm9_final_d.h"

int FdNatify_ProcessPacket(int sock, FdNatInfo *nat)
{
    FdNatifyPkt pkt;
    FdSockAddrIn from_addr;
    int from_len = sizeof(FdSockAddrIn);

    if (FdNatify_ReceivedFlagsDat[3] && FdNatify_ReceivedFlagsDat[2] && FdNatify_ReceivedFlagsDat[1] &&
        FdNatify_ReceivedFlagsDat[6] && FdNatify_ReceivedFlagsDat[0] && FdNatify_ReceivedFlagsDat[4] &&
        FdNatify_ReceivedFlagsDat[5])
        return 0;

    if (sock != -1 && FdGs_SocketCanRecv(sock)) {
        do {
            u8 pkt_type;
            int nbytes = FdGs_SocketRecvFrom(sock, FdNatify_RecvBufDat, 0x200, 0, &from_addr, &from_len);
            if (nbytes == -1)
                break;
            if (FdCrt_MemCmp(FdNatify_RecvBufDat, FdNatNeg_MagicBytesDat, 6))
                return 1;
            pkt_type = FdNatify_RecvBufDat[7];
            if (nbytes < 0x15)
                return 1;
            if (pkt_type == 2) {
                __memcpy(&pkt, FdNatify_RecvBufDat, 0x15);
                switch (pkt.port_type) {
                case 1:
                    FdNatify_ReceivedFlagsDat[3] = 1;
                    break;
                case 2:
                    nat->ip_restricted = 0;
                    FdNatify_ReceivedFlagsDat[2] = 1;
                    break;
                case 3:
                    nat->port_restricted = 0;
                    FdNatify_ReceivedFlagsDat[1] = 1;
                    break;
                }
            } else if (pkt_type == 0xb) {
                __memcpy(&pkt, FdNatify_RecvBufDat, 0x15);
                pkt.cookie = FD_BSWAP32_U8(pkt.cookie);
                switch (pkt.cookie) {
                case 0:
                    FdNatify_ReceivedFlagsDat[6] = 1;
                    break;
                case 3:
                    FdNatify_ReceivedFlagsDat[0] = 1;
                    break;
                case 1:
                    FdNatify_ReceivedFlagsDat[4] = 1;
                    break;
                case 2:
                    FdNatify_ReceivedFlagsDat[5] = 1;
                    break;
                }
                nat->mappings[pkt.cookie].priv_ip = FdNatify_GetLocalIp();
                nat->mappings[pkt.cookie].priv_port = FD_NTOHS(FdNatify_GetLocalPort(sock));
                nat->mappings[pkt.cookie].pub_ip = pkt.pub_ip;
                nat->mappings[pkt.cookie].pub_port = FD_NTOHS(pkt.pub_port);
                FdNatify_RecordMapping(&nat->mappings[pkt.cookie]);
            }
        } while (sock != -1 && FdGs_SocketCanRecv(sock));
    }
    return 1;
}

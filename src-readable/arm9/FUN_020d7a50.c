// FUN_020d7a50 - readable. matched: src/arm9/FUN_020d7a50.c
/* Construct and send a GameSpy ServerBrowsing QR2 or legacy UDP query packet to a target server and enqueue it. */
#include "psz_arm9_final_d.h"

void FdSb_SendServerQuery(FdSbQueryEngine *qe, FdSbServer *server)
{
    u8 pkt_buf[256];
    FdSockAddrIn dst_addr;
    u32 challenge;
    int sent = 0;
    int pkt_len;

    dst_addr.sin_family = 2;
    server->update_time = FdGs_CurrentTime();
    if ((server->flags & 0x20) == 0) {
        if (qe->query_version == 1) {
            if (server->flags & 0x80) {
                pkt_buf[0] = 0xfe;
                pkt_buf[1] = 0xfd;
                pkt_buf[2] = 9;
                __memcpy(pkt_buf + 3, &server->update_time, 4);
                pkt_len = 7;
            } else {
                challenge = FD_BSWAP32_LR(server->challenge);
                pkt_buf[0] = 0xfe;
                pkt_buf[1] = 0xfd;
                pkt_buf[2] = 0;
                __memcpy(pkt_buf + 3, &server->update_time, 4);
                {
                    int pos = 0;
                    pos += 7;
                    if (challenge) {
                        __memcpy(pkt_buf + pos, &challenge, 4);
                        pos += 4;
                    }
                    if (server->flags & 4) {
                        int idx;
                        pkt_buf[pos++] = FD_AS_U8(qe->num_basic_fields);
                        for (idx = 0; idx < qe->num_basic_fields; idx++)
                            pkt_buf[pos++] = qe->basic_fields[idx];
                        pkt_buf[pos] = 0;
                        pkt_buf[pos + 1] = 0;
                        pkt_len = pos + 2;
                    } else {
                        pkt_buf[pos] = 0xff;
                        pkt_buf[pos + 1] = 0xff;
                        pkt_buf[pos + 2] = 0xff;
                        pkt_buf[pos + 3] = 1;
                        pkt_len = pos + 4;
                    }
                }
            }
        } else if (server->flags & 4) {
            __memcpy(pkt_buf, FdSb_LegacyBasicQueryDat, 13);
            pkt_len = 13;
        } else {
            __memcpy(pkt_buf, FdSb_LegacyFullQueryDat, 8);
            pkt_len = 8;
        }
        if (server->public_ip == qe->my_public_ip && (server->flags2 & 2)) {
            dst_addr.sin_addr = server->private_ip;
            dst_addr.sin_port = server->private_port;
        } else {
            dst_addr.sin_addr = server->public_ip;
            dst_addr.sin_port = server->public_port;
        }
        FdGs_SocketSendTo(qe->sock, pkt_buf, pkt_len, 0, &dst_addr, sizeof(FdSockAddrIn));
        sent = 1;
    }
    if (sent)
        FdSb_ListAppend(qe->query_list, server);
    else
        server->update_time = 0;
}

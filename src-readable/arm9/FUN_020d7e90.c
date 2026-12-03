// FUN_020d7e90 - readable. matched: src/arm9/FUN_020d7e90.c
/* Drain incoming query or ICMP responses from the ServerBrowsing socket and dispatch them to the matching pending server. */
#include "psz_arm9_final_d.h"

void FdSb_ProcessIncomingQueries(FdSbQueryEngineEx *qe, int is_icmp)
{
    char recv_buf[2048];
    FdSockAddrIn from_addr;
    int addr_len = sizeof(FdSockAddrIn);
    int sock = 0;

    if (!is_icmp)
        sock = qe->sock;
    if (!FdGs_SocketCanRecv(sock))
        return;
    do {
        int nbytes = FdGs_SocketRecvFrom(sock, recv_buf, 0x7ff, 0, &from_addr, &addr_len);
        FdSbServerFull *cur;
        if (nbytes == -1)
            break;
        recv_buf[nbytes] = 0;
        for (cur = qe->query_list_head; cur; cur = cur->next) {
            if (!((is_icmp && (cur->flags2 & 8) && cur->icmp_ip == from_addr.sin_addr) ||
                  (cur->public_ip == from_addr.sin_addr && (cur->public_port == from_addr.sin_port || is_icmp)) ||
                  (cur->public_ip == qe->my_public_ip && (cur->flags2 & 2) &&
                   cur->private_ip == from_addr.sin_addr && cur->private_port == from_addr.sin_port)))
                continue;
            if (is_icmp) {
                if (!FdSb_ParseIcmpResponse(qe, cur, recv_buf, nbytes))
                    continue;
                break;
            } else {
                if (qe->query_version == 1)
                    FdSb_ParseQueryResponse(FD_AS_PTR_AS(FdSbQueryEngine, qe), FD_AS_PTR_AS(FdSbServer, cur), recv_buf, nbytes);
                else
                    FdSb_ParseLegacyResponse(qe, cur, recv_buf, nbytes);
                break;
            }
        }
    } while (FdGs_SocketCanRecv(sock));
}

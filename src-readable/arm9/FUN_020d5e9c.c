// FUN_020d5e9c - readable. matched: src/arm9/FUN_020d5e9c.c
/* Advance a NatNeg client state machine: poll Natify/UDP sockets, retransmit INIT/ping/report packets, and trigger completion. */
#include "psz_arm9_final_d.h"

void FdNatNeg_ThinkClient(FdNatNegClient *client)
{
    FdSockAddrIn from_addr;
    int addr_len = sizeof(FdSockAddrIn);
    FdSockAddrIn peer_addr;

    if (FdNatNeg_GlobalsDat[7]) {
        FdNatNeg_GlobalsDat[7] = FdNatNeg_PollNatify(FdNatNeg_NatifySocksDat[2]);
        FdNatNeg_GlobalsDat[7] = FdNatNeg_PollNatify(FdNatNeg_NatifySocksDat[1]);
    }
    if (!client)
        return;
    if (client->state == 4) {
        FdNatNeg_CancelClient(client);
        return;
    }
    if (client->neg_sock != -1 && FdGs_SocketCanRecv(client->neg_sock)) {
        do {
            int nbytes = FdGs_SocketRecvFrom(client->neg_sock, FdNatNeg_RecvBufDat, 0x200, 0, &from_addr, &addr_len);
            if (nbytes == -1)
                break;
            FdNatNeg_ProcessData(FdNatNeg_RecvBufDat, nbytes, &from_addr);
            if (client->state == 4)
                break;
        } while (client->neg_sock != -1 && FdGs_SocketCanRecv(client->neg_sock));
    }
    if ((client->state == 0 || client->state == 2) && FdGs_CurrentTime() > client->retry_time) {
        if (client->retry_count > client->max_retries) {
            if (client->state == 0)
                FdNatNeg_FinishClient(client, 2, -1, 0);
            else
                FdNatNeg_FinishClient(client, 3, -1, 0);
        } else {
            client->retry_count += 1;
            if (client->state == 0)
                FdNatNeg_SendInitPackets(client);
            else
                FdNatNeg_SendConnectPing(client);
        }
    }
    if (client->state == 3 && FdGs_CurrentTime() > client->retry_time) {
        u16 port;
        peer_addr.sin_family = 2;
        port = client->peer_port;
        peer_addr.sin_port = FD_NTOHS_S32(port);
        peer_addr.sin_addr = client->peer_ip;
        if (client->game_sock == -1)
            FdNatNeg_FinishClient(client, 0, client->neg_sock, &peer_addr);
        else
            FdNatNeg_FinishClient(client, 0, client->game_sock, &peer_addr);
    }
    if (client->state == 1 && FdGs_CurrentTime() > client->retry_time)
        FdNatNeg_FinishClient(client, 1, -1, 0);
    if (client->state == 5 && FdGs_CurrentTime() > client->retry_time) {
        if (client->retry_count > client->max_retries) {
            client->done_cb(client->done_arg0, client->done_arg1, client->done_payload, client->user_data);
            if (client->game_sock == -1)
                client->neg_sock = -1;
            FdNatNeg_RemoveByCookie(client->cookie);
            return;
        } else {
            FdNatNeg_SendReport(client);
            client->retry_count += 1;
            client->retry_time = FdGs_CurrentTime() + 1000;
        }
    }
}

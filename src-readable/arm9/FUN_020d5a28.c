// FUN_020d5a28 - readable. matched: src/arm9/FUN_020d5a28.c
/* Build and transmit NatNeg INIT packets to the three matchmaker servers and schedule the retry timer. */
#include "psz_arm9_final_d.h"

#pragma opt_propagation off

void FdNatNeg_SendInitPackets(FdNatNegClient *client)
{
    FdNatNegInitPkt packet;
    FdNatNegInitPkt *pkt = &packet;
    u32 local_ip, pkt_len;
    u16 local_port;

    pkt->magic[0] = FdNatNeg_MagicBytesDat[0];
    pkt->magic[1] = FdNatNeg_MagicBytesDat[1];
    pkt->magic[2] = FdNatNeg_MagicBytesDat[2];
    pkt->magic[3] = FdNatNeg_MagicBytesDat[3];
    pkt->magic[4] = FdNatNeg_MagicBytesDat[4];
    pkt->magic[5] = FdNatNeg_MagicBytesDat[5];
    pkt->version = 3;
    pkt->packet_type = 0;
    pkt->cookie = FD_HTONL(client->cookie);
    pkt->client_index = FD_AS_U8(client->client_index);
    pkt->use_game_port = FD_AS_U8(client->game_sock != -1);

    local_ip = FD_HTONL(FdNatNeg_GetLocalIp());
    packet.local_ip[0] = FD_AS_U8(local_ip >> 24);
    packet.local_ip[1] = FD_AS_U8(local_ip >> 16);
    packet.local_ip[2] = FD_AS_U8(local_ip >> 8);
    packet.local_ip[3] = FD_AS_U8(local_ip);
    packet.local_port[0] = 0;
    packet.local_port[1] = 0;

    FdCrt_StrCpy(packet.gamename, FdGp_GameNameBufDat);
    pkt_len = FdCrt_StrLen(FdGp_GameNameBufDat) + 22;

    if (pkt->use_game_port && !client->init_ack_0) {
        pkt->port_type = 0;
        FdNatNeg_SendPacket(client->game_sock, FdNatNeg_GlobalsDat[10], 0x6cfd, pkt, pkt_len);
    }
    if (!client->init_ack_1) {
        pkt->port_type = 1;
        FdNatNeg_SendPacket(client->neg_sock, FdNatNeg_GlobalsDat[10], 0x6cfd, pkt, pkt_len);
    }

    local_port = FD_NTOHS(FdNatNeg_GetLocalPort(pkt->use_game_port ? client->game_sock : client->neg_sock));
    packet.local_port[0] = FD_AS_U8(FD_AS_INT(local_port) >> 8);
    packet.local_port[1] = FD_AS_U8(local_port);

    if (!client->init_ack_2) {
        pkt->port_type = 2;
        FdNatNeg_SendPacket(client->neg_sock, FdNatNeg_GlobalsDat[9], 0x6cfd, pkt, pkt_len);
    }
    if (!client->init_ack_3) {
        pkt->port_type = 3;
        FdNatNeg_SendPacket(client->neg_sock, FdNatNeg_GlobalsDat[8], 0x6cfd, pkt, pkt_len);
    }
    client->retry_time = FdGs_CurrentTime() + 500;
    client->max_retries = 10;
}

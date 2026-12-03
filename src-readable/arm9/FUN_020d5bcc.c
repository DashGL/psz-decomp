// FUN_020d5bcc - readable. matched: src/arm9/FUN_020d5bcc.c
/* Send a NATNeg direct connect-ping packet to the peer's guessed endpoint and arm retry timing. */
#include "psz_upper_v9.h"

void NatNeg_SendPingPacket(NatNegNegotiator *neg)
{
    NatNegPacket pkt;

    __memcpy(pkt.magic, g_NatNegMagicBytes, NN_MAGIC_LEN);
    pkt.version = NN_PROTO_VERSION;
    pkt.packet_type = NN_PKT_CONNECT_PING;
    pkt.cookie = UPPER9_BSWAP32_BYTE(neg->cookie);
    pkt.body.connect.remote_ip = neg->guessed_ip;
    pkt.body.connect.remote_port = UPPER9_BSWAP16(neg->guessed_port);
    pkt.body.connect.got_data = neg->got_remote_data;
    pkt.body.connect.finished = UPPER9_TO_U8(UPPER9_BOOL_SELECT(neg->state != NN_STATE_CONNECTING));
    NatNeg_SendPacket(neg->game_sock != NN_SOCK_INVALID ? neg->game_sock : neg->negotiate_sock, neg->guessed_ip, neg->guessed_port, &pkt, NN_PKT_PING_SIZE);
    neg->retry_time = Gs_CurrentTime() + NN_PING_RETRY_MS;
    neg->max_retry_count = NN_PING_RETRY_COUNT;
    if (neg->got_remote_data)
        neg->send_got_remote_data = 1;
}

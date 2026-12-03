// FUN_020d5df0 - readable. matched: src/arm9/FUN_020d5df0.c
/* Allocate and initialize a NATNeg negotiator, open its UDP socket, and send initial handshake packets. */
#include "psz_upper_v9.h"

s32 NatNeg_BeginInternal(s32 game_sock, u32 cookie, s32 client_index, NatNegProgressCb progress_cb, NatNegCompletedCb completed_cb, void *user_data)
{
    NatNegNegotiator *neg;
    if (g_GsAvailStatus != 1)
        return NN_ERR_SOCKET;
    if (!NatNeg_ResolveServers())
        return NN_ERR_DNS;
    neg = NatNeg_AddNegotiator();
    if (!neg)
        return NN_ERR_ALLOC;
    neg->game_sock = game_sock;
    neg->client_index = client_index;
    neg->cookie = cookie;
    neg->progress_cb = progress_cb;
    neg->completed_cb = completed_cb;
    neg->user_data = user_data;
    neg->negotiate_sock = Gs_Socket(NN_AF_INET, NN_SOCK_DGRAM, 0);
    neg->retry_count = 0;
    neg->got_remote_data = 0;
    neg->send_got_remote_data = 0;
    neg->guessed_ip = 0;
    neg->guessed_port = 0;
    neg->max_retry_count = 0;
    neg->result = NN_INIT_RESULT_PENDING;
    if (neg->negotiate_sock == NN_SOCK_INVALID) {
        NatNeg_RemoveNegotiator(neg);
        return NN_ERR_SOCKET;
    }
    NatNeg_SendInitPackets(neg);
    return 0;
}

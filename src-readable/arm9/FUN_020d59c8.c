// FUN_020d59c8 - readable. matched: src/arm9/FUN_020d59c8.c
/* Record NATNeg negotiation completion, invoking callback immediately or starting ack retries. */
#include "psz_upper_v8.h"

void NatNeg_SendConnectComplete(NatNegNegotiator *neg, s32 result, s32 sock, NatNegPeerAddr *peer_addr)
{
    neg->result = result;
    neg->connected_sock = sock;
    if (peer_addr)
        neg->peer_addr = *peer_addr;
    if (UPPER8_TO_U32(result - 1) <= 1) {
        neg->state = NATNEG_STATE_COMPLETED;
        neg->completed_cb(neg->result, neg->connected_sock, &neg->peer_addr, neg->user_data);
        NatNeg_CancelNegotiator(neg->cookie);
    } else {
        NatNeg_SendConnectAck(neg);
        neg->state = NATNEG_STATE_CONNECT_ACK;
        neg->retry_time = Gs_CurrentTime() + NATNEG_ACK_RETRY_MS;
        neg->send_retry_count = 0;
        neg->max_retries = NATNEG_ACK_MAX_RETRIES;
    }
}

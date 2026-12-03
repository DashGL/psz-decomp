// FUN_020cf268 - readable. matched: src/arm9/FUN_020cf268.c
/* Format a GameSpy GP peer message packet, append it to the peer's send queue, and extend its timeout by 10 s. */
#include "psz_game_v10.h"

int GpPeer_QueueMessage(void *conn, G10GpPeerNode *peer, int msg_type, const char *body)
{
    int body_len;
    int status;

    if (!peer)
        return G10_GP_RESULT_PARAM_ERROR;
    if (!body)
        return G10_GP_RESULT_PARAM_ERROR;
    body_len = G10_StrLen(body);
    {
        int pkt[6] = {0};
        pkt[4] = msg_type;
        status = G10_GpBufAppendStr(conn, pkt, G10_GpTagType);
        if (!status) {
            status = G10_GpBufAppendInt(conn, pkt, msg_type);
            if (!status) {
                status = G10_GpBufAppendStr(conn, pkt, G10_GpTagLen);
                if (!status) {
                    status = G10_GpBufAppendInt(conn, pkt, body_len);
                    if (!status) {
                        status = G10_GpBufAppendStr(conn, pkt, G10_GpTagMsg);
                        if (!status) {
                            pkt[5] = pkt[2];
                            status = G10_GpBufAppendBytes(conn, pkt, body, body_len);
                            if (!status) {
                                status = G10_GpBufAppendChar(conn, pkt, 0);
                                if (!status) {
                                    G10_DArrayAppend(peer->msg_queue, pkt);
                                    peer->timeout_ms = G10_GsCurrentTimeMs(0) + G10_GP_PEER_TIMEOUT_MS;
                                    return G10_GP_RESULT_OK;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return status;
}

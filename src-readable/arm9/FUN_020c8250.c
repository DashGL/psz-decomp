// FUN_020c8250 - readable. matched: src/arm9/FUN_020c8250.c
/* Accept an incoming GT2 connection matching a registered peer cookie, or delegate/reject unknown attempts. */
#include "psz_game_v10.h"

void Gt2Nat_OnConnectAttempt(int socket, int conn, int remote_ip, u16 remote_port, int latency, const char *msg, int msg_len)
{
    G10Gt2NatMgr *mgr = G10_Gt2GetMgr();
    G10Gt2PendingConn pending;
    void *callbacks[4];

    if (msg_len >= G10_GT2_COOKIE_LEN) {
        G10_COPY_GT2_COOKIE_DS(&pending.cookie, msg);
        pending.remote_ip = remote_ip;
        pending.remote_port = G10_AS_S16(remote_port);
        pending.conn_handle = conn;
        G10_DArrayAppend(mgr->pending_conns, &pending);
        if (G10_DArraySearch(mgr->peer_list, &pending.cookie, G10_FN_PTR(G10_Gt2CookieCmpKey), 0, 0) != -1) {
            callbacks[2] = G10_FN_PTR(G10_Gt2ConnClosedCb);
            callbacks[0] = G10_FN_PTR(G10_Gt2ConnConnectedCb);
            callbacks[3] = G10_FN_PTR(G10_Gt2ConnPingCb);
            callbacks[1] = G10_FN_PTR(Gt2Nat_OnRecvPacket);
            G10_Gt2Accept(pending.conn_handle, callbacks);
            return;
        }
    }
    if (mgr->on_connect_attempt) {
        mgr->on_connect_attempt(remote_ip, remote_port, latency, msg, msg_len, mgr->user_data);
        return;
    }
    G10_Gt2Reject(conn, 0, 0);
    G10_DArrayDeleteAt(mgr->pending_conns, G10_DArrayLength(mgr->pending_conns) - 1);
}

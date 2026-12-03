// FUN_020c8318 - readable. matched: src/arm9/FUN_020c8318.c
/* Initialize the GT2/NAT transport singleton, bind its socket, allocate peer tables, and install callbacks. */
#include "psz_game_v10.h"

int Gt2Nat_Startup(u16 port, int out_buf_size, int in_buf_size, int on_unrec, int on_conn, int on_closed, int on_ping, int on_recv, int on_err, int on_attempt, int user_data)
{
    u8 addr_str[0x18];
    G10Gt2NatMgr *mgr = G10_Gt2GetMgr();

    if (!out_buf_size)
        out_buf_size = G10_GT2_DEFAULT_OUT_BUF;
    if (!in_buf_size)
        in_buf_size = G10_GT2_DEFAULT_IN_BUF;
    mgr->on_unrecognized = on_unrec;
    mgr->on_socket_error = on_err;
    mgr->on_connected = G10_FN_PTR(on_conn);
    mgr->on_closed = on_closed;
    mgr->on_ping = on_ping;
    mgr->on_recv = G10_FN_PTR(on_recv);
    mgr->on_connect_attempt = G10_FN_PTR(on_attempt);
    G10_Gt2AddressToString(0, port, addr_str);
    if (G10_Gt2CreateSocket(mgr, addr_str, in_buf_size, out_buf_size, G10_FN_PTR(G10_Gt2SocketErrorCb)))
        return G10_GT2_ERR_SOCKET_FAIL;
    mgr->pending_conns = G10_DArrayNew(G10_GT2_PENDING_ELEM_SIZE, 1, 0);
    if (!mgr->pending_conns)
        return G10_GT2_ERR_OUT_OF_MEM;
    mgr->peer_list = G10_DArrayNew(G10_GT2_PEER_ELEM_SIZE, 1, G10_FN_PTR(G10_Gt2PeerFreeCb));
    if (!mgr->peer_list)
        return G10_GT2_ERR_OUT_OF_MEM;
    G10_Gt2SetUnrecognizedCb(mgr->socket_handle, G10_FN_PTR(G10_Gt2UnrecognizedCb));
    G10_Gt2Listen(mgr->socket_handle, G10_FN_PTR(Gt2Nat_OnConnectAttempt));
    mgr->local_ip = G10_Gt2GetLocalIp(mgr->socket_handle);
    mgr->local_port = G10_AS_S16(G10_Gt2GetLocalPort(mgr->socket_handle));
    mgr->flags_30 = 0;
    mgr->initialized = 1;
    if (user_data)
        mgr->user_data = user_data;
    else
        mgr->user_data = 0;
    return G10_GT2_ERR_OK;
}

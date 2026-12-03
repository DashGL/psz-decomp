// FUN_020cbb28 - readable. matched: src/arm9/FUN_020cbb28.c
/* Start the GT2 peer transport (scanning ports 0x1964..0x19c8), register peer callbacks, and connect the GP login socket. */
#include "psz_game_v10.h"

int GpConn_StartTransport(G10GpConn *conn, G10GpOp *op)
{
    G10GpConnInner *inner = conn->inner;
    u16 port;
    int status, sock_err;
    G10SockAddrIn sa;
    G10HostEnt *host;

    crt_strncpy(inner->peer_cookie, G10_GpDefaultCookie, 16);
    if (!G10_Gt2IsStarted()) {
        port = G10_GP_PORT_SCAN_START;
        status = Gt2Nat_Startup(port, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        if (status) {
            while (status && port < G10_GP_PORT_SCAN_END) {
                ++port;
                status = Gt2Nat_Startup(port, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (status) {
                G10_GpSetErrorCode(conn, 8, G10_GpErrGt2Init);
                G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
                return G10_GP_RESULT_PARAM_ERROR;
            }
        }
        if (!inner->use_uniquenick)
            inner->peer_listen_port = port;
    } else
        inner->peer_listen_port = G10_Gt2GetBoundPort();
    if (G10_Gt2RegisterPeer(inner->peer_cookie, inner->peer_cookie, 0, G10_FN_PTR(G10_GpPeerOnConnectCb),
            G10_FN_PTR(G10_GpPeerOnCloseCb), G10_FN_PTR(G10_GpPeerOnPingCb), G10_FN_PTR(GpPeer_AppendRecvData), conn)) {
        G10_GpSetErrorCode(conn, 8, G10_GpErrGt2Register);
        G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
        return G10_GP_RESULT_PARAM_ERROR;
    }
    if (inner->use_uniquenick)
        inner->peer_listen_port = 0;
    inner->cm_sock = G10_SockCreate(G10_AF_INET, G10_SOCK_STREAM, 0);
    if (inner->cm_sock == -1) {
        G10_GpSetErrorCode(conn, 5, G10_GpErrCmSockCreate);
        G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
        return G10_GP_RESULT_PARAM_ERROR;
    }
    if (!G10_SockSetBlocking(inner->cm_sock, 0)) {
        G10_GpSetErrorCode(conn, 5, G10_GpErrCmSockNonBlock);
        G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
        return G10_GP_RESULT_PARAM_ERROR;
    }
    G10_CLEAR_SOCKADDR(&sa);
    sa.family = G10_AF_INET;
    if (G10_SockInetAddr(G10_GpCmHostName) == ~0u) {
        host = G10_SocGetHostByName(G10_GpCmHostName);
        if (!host) {
            G10_GpSetErrorCode(conn, 5, G10_GpErrCmDnsLookup);
            G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
            return G10_GP_RESULT_PARAM_ERROR;
        }
        sa.addr = **host->addr_list;
    } else
        sa.addr = G10_SockInetAddr(G10_GpCmHostName);
    if (!sa.addr)
        G10_AssertFail(G10_GpAssertCmAddr, G10_GpAssertCmMsg, G10_GpAssertCmFile, 0xd3);
    sa.port = G10_GP_LOGIN_PORT_BE;
    if (G10_SockConnect(inner->cm_sock, &sa, sizeof(G10SockAddrIn)) == -1) {
        sock_err = G10_SockGetError(inner->cm_sock);
        if (sock_err != G10_SOCK_EWOULDBLOCK_A && sock_err != G10_SOCK_EWOULDBLOCK_B && sock_err != G10_SOCK_EWOULDBLOCK_C) {
            G10_GpSetErrorCode(conn, 5, G10_GpErrCmConnect);
            G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
            return G10_GP_RESULT_PARAM_ERROR;
        }
    }
    op->reserved_14 = 1;
    inner->connect_state = G10_GP_CONNECT_STATE_CONNECTING;
    return G10_GP_RESULT_OK;
}

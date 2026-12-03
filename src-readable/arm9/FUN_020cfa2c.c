// FUN_020cfa2c - readable. matched: src/arm9/FUN_020cfa2c.c
/* Allocate a GameSpy GP search socket buffer, resolve the search server hostname, and start a non-blocking TCP connect. */
#include "psz_game_v10.h"

int GpSearch_StartConnect(void *conn, G10GpSearchOp *op)
{
    G10SockAddrIn sa;
    G10GpSearchData *data = op->data;
    G10HostEnt *host;
    int err;

    data->recv_cap = G10_GP_SEARCH_BUF_SIZE;
    data->recv_buf = G10_GsMalloc(G10_GP_SEARCH_BUF_SIZE + 1);
    if (!data->recv_buf) {
        G10_GpSetErrorString(conn, G10_GpErrOutOfMemSearch);
        return G10_GP_RESULT_MEM_ERROR;
    }
    data->sock = G10_SockCreate(G10_AF_INET, G10_SOCK_STREAM, 0);
    if (data->sock == -1) {
        G10_GpSetErrorCode(conn, 5, G10_GpErrSockCreate);
        G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
        return G10_GP_RESULT_PARAM_ERROR;
    }
    if (!G10_SockSetBlocking(data->sock, 0)) {
        G10_GpSetErrorCode(conn, 5, G10_GpErrSockNonBlock);
        G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
        return G10_GP_RESULT_PARAM_ERROR;
    }
    host = G10_SocGetHostByName(G10_GpSearchHostName);
    if (!host) {
        G10_GpSetErrorCode(conn, 5, G10_GpErrDnsLookup);
        G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
        return G10_GP_RESULT_PARAM_ERROR;
    }
    G10_CLEAR_SOCKADDR(&sa);
    sa.family = G10_AF_INET;
    sa.addr = **host->addr_list;
    if (!sa.addr)
        G10_AssertFail(G10_GpAssertHostAddr, G10_GpAssertMsgSearch, G10_GpAssertFileSearch, 0x5a);
    sa.port = G10_GP_SEARCH_PORT_BE;
    if (G10_SockConnect(data->sock, &sa, sizeof(G10SockAddrIn)) == -1) {
        err = G10_SockGetError(data->sock);
        if (err != G10_SOCK_EWOULDBLOCK_A && err != G10_SOCK_EWOULDBLOCK_B && err != G10_SOCK_EWOULDBLOCK_C) {
            G10_GpSetErrorCode(conn, 5, G10_GpErrSockConnect);
            G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
            return G10_GP_RESULT_PARAM_ERROR;
        }
    }
    op->state = 1;
    data->start_tick = G10_GsGetTickCount();
    return G10_GP_RESULT_OK;
}

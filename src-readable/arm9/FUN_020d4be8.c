// FUN_020d4be8 - readable. matched: src/arm9/FUN_020d4be8.c
/* Allocate and initialize a GT2 UDP socket, connection table, closed-list array, and optional local address binding. */
#include "psz_arm9_final_d.h"

int FdGt2_CreateSocket(FdGt2Socket **sock_out, const char *local_addr, int in_buf_sz, int out_buf_sz, void *err_cb, int proto_type)
{
    FdSockAddrIn sin;
    u32 local_ip;
    u16 local_port;
    FdGt2Socket *sock = 0;

    FdGs_SocketStartup();
    if (out_buf_sz == 0)
        out_buf_sz = 0x10000;
    if (in_buf_sz == 0)
        in_buf_sz = 0x10000;
    if (!FdGt2_StringToAddress(local_addr, &local_ip, &local_port))
        return 4;
    sock = FdGs_Malloc(sizeof(FdGt2Socket));
    if (!sock)
        return 1;
    FdCrt_MemSet(sock, 0, sizeof(FdGt2Socket));
    sock->sock = -1;
    sock->out_buf_size = out_buf_sz;
    sock->in_buf_size = in_buf_sz;
    sock->socket_error_cb = err_cb;
    sock->connections = FdGs_TableNew(4, 32, 2, FD_FN_PTR(FdGt2_ConnHashFn), FD_FN_PTR(FdGt2_ConnCmpFn), 0);
    if (!sock->connections) {
        FdGs_Free(sock);
        return 1;
    }
    sock->closed_connections = FdGs_DArrayNew(4, 4, FdGt2_ConnFreeFn);
    if (!sock->closed_connections) {
        FdGs_TableFree(sock->connections);
        FdGs_Free(sock);
        return 1;
    }
    sock->sock = FdGs_SocketCreate(2, 2, 0);
    sock->protocol_type = proto_type;
    if (proto_type == 3)
        sock->protocol_offset = 0;
    else
        sock->protocol_offset = proto_type;
    if (sock->sock == -1) {
        FdGs_TableFree(sock->connections);
        FdGs_DArrayFree(sock->closed_connections);
        FdGs_Free(sock);
        return 3;
    }
    FD_ZERO_SOCKADDR(sin);
    sin.sin_family = 2;
    sin.sin_addr = local_ip;
    sin.sin_port = FD_HTONS(local_port);
    if (proto_type != 3) {
        if (FdGs_SocketBind(sock->sock, &sin, sizeof(FdSockAddrIn)) == -1) {
            FdGs_SocketClose(sock->sock);
            FdGs_TableFree(sock->connections);
            FdGs_DArrayFree(sock->closed_connections);
            FdGs_Free(sock);
            return 3;
        }
    }
    {
        int addr_len = sizeof(FdSockAddrIn);
        FdGs_SocketGetSockName(sock->sock, &sin, &addr_len);
    }
    sock->local_ip = sin.sin_addr;
    sock->local_port = FD_HTONS(sin.sin_port);
    *sock_out = sock;
    return 0;
}

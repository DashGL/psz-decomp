// FUN_02026538 - readable. matched: src/arm9/FUN_02026538.c
/* Connect a SOCL stream socket to a remote endpoint or store the default peer for UDP. */
#include "psz_nns_arm_v4.h"

s32 SOCL_Connect(SoclSocket4 *sock, u16 remote_port, u32 remote_ip)
{
    if (SOCL_SocketIsInvalid4(sock) || (NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CLOSING_WRITE))
        return SOCL_ERR_EINVAL;
    if (!nns4_socl_check_open(sock))
        return SOCL_ERR_ENETRESET_V4;
    if (nns4_socl_is_stream(sock)) {
        s32 bind_status;

        if (NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CONNECTED)
            return NNS4_SOCL_SELECT_BLOCK_ERR(sock, SOCL_ERR_EISCONN);
        if (NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CONNECTING)
            return NNS4_SOCL_CONNECT_ERR_OR_BUSY(sock, g_SoclConnectBusyErr);
        sock->remote_port = remote_port;
        sock->remote_ip = remote_ip;
        bind_status = SOCL_Bind4(sock);
        return NNS4_SOCL_SELECT_CONNECT_RET(sock, bind_status);
    }
    sock->remote_port = remote_port;
    sock->remote_ip = remote_ip;
    return 0;
}

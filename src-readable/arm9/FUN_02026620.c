// FUN_02026620 - readable. matched: src/arm9/FUN_02026620.c
/* Enqueue a bind command packet with the socket's local/remote ports and IP onto its recv pipe. */
#include "psz_nns_arm_v3.h"

s32 SOCL_Bind(SoclSocket3 *sock)
{
    SoclCmdPacket3 *pkt = SOCLi_CreateCommandPacket(NNS3_FN_PTR(SOCLi_BindCallBack), sock, sock->flag_block);

    if (!pkt)
        return SOCL_ERR_ENOBUFS;
    pkt->local_port = sock->local_port;
    pkt->remote_port = sock->remote_port;
    pkt->remote_ip = sock->remote_ip;
    sock->state_flags |= SOCL_SOCK_FLAG_BOUND;
    return SOCLi_ExecCommandPacketInRecvPipe(sock, pkt);
}

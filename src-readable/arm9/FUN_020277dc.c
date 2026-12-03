// FUN_020277dc - readable. matched: src/arm9/FUN_020277dc.c
/* Shut down a SOCL socket's CPS connection and move it from the active list to trash. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_CloseSocketCallBack(SoclCmdPacket4 *pkt)
{
    SoclSocket4 *sock = pkt->socket;
    OSIntrMode irq_state;

    if (nns4_socl_is_stream(sock)) {
        OS_JoinThread4(sock->send_pipe->thread);
        CPS_SocClose4();
        CPS_SocShutdownWait4();
        CPS_SocRelease4();
    }
    CPS_SocUnRegister4();
    sock->state_flags &= ~SOCL_FLAG_CONN_MASK;
    SOCLi_SendCommandPacket4(NNS4_SOCL_SELECT_CTRL_PIPE(sock), 0);
    irq_state = OS_DisableInterrupts();
    SOCLi_SocketUnregister4(sock);
    SOCLi_SocketRegisterTrash4(sock);
    OS_RestoreInterrupts(irq_state);
    sock->state_flags |= SOCL_FLAG_CLOSED;
    return 0;
}

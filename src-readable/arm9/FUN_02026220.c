// FUN_02026220 - readable. matched: src/arm9/FUN_02026220.c
/* Allocate memory for a SOCL socket and its pipes, zero-initialize, and register it. */
#include "psz_nns_arm_v3.h"

SoclSocket3 *SOCLi_AllocSocket(const SoclSocketParam *sock_spec)
{
    SoclSocket3 *sock;
    OSIntrMode irq;
    s32 total_bytes = SOCLi_CalcSocketSize(sock_spec);

    irq = OS_DisableInterrupts();
    sock = g_SoclConfig->alloc_fn(total_bytes);
    if (sock) {
        MI_CpuFill8(sock, 0, NNS3_U32(total_bytes));
        SOCLi_InitSocketPipes(sock, sock_spec);
        SOCLi_SocketRegister(sock);
    }
    OS_RestoreInterrupts(irq);
    return sock;
}

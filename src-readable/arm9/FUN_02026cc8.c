// FUN_02026cc8 - readable. matched: src/arm9/FUN_02026cc8.c
/* Atomically acknowledge all pending consumed receive bytes back to the CPS socket layer. */
#include <psz_nns_arm_v2.h>

s32 SOCLi_ConsumeBufferNow(SoclSocket *sock)
{
    SoclRecvPipe *pipe = sock->recv_pipe;
    OSIntrMode saved_irq = OS_DisableInterrupts();
    s32 pending_bytes = pipe->consumed;

    if (pending_bytes) {
        pipe->consumed = 0;
        CPS_SocConsume(pending_bytes, 0);
    }
    OS_RestoreInterrupts(saved_irq);
    return pending_bytes;
}

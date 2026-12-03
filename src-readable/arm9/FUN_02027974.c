// FUN_02027974 - readable. matched: src/arm9/FUN_02027974.c
/* Join a SOCL command pipe worker thread and cancel all queued command packets. */
#include "psz_nns_arm_v4.h"

void SOCLi_DrainAndJoinPipe(SoclRecvPipe4 *pipe)
{
    OSIntrMode irq_state;
    SoclCmdPacket4 *pending_pkt;

    if (!pipe)
        return;
    OS_JoinThread4(pipe->thread);
    irq_state = OS_DisableInterrupts();
    OS_DisableScheduler4();
    while (OS_ReceiveMessage4(pipe->msg_queue, &pending_pkt, 0)) {
        if (pending_pkt) {
            if (pending_pkt->reply_queue)
                OS_SendMessage4(pending_pkt->reply_queue, NNS4_PTR(SOCL_ERR_ECANCELED), 0);
            SOCLi_FreeCommandPacket4(pending_pkt);
        }
    }
    OS_EnableScheduler4();
    OS_RescheduleThread4();
    OS_RestoreInterrupts(irq_state);
}

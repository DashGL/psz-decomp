// FUN_020260c0 - readable. matched: src/arm9/FUN_020260c0.c
/* SOCL pipe worker loop: peek, execute, dequeue, reply to, and free command packets. */
#include "psz_nns_arm_v4.h"

void SOCLi_CommandPipeThread(void *msg_queue)
{
    SoclCmdPacket4 *cmd_pkt;

    while (1) {
        OSIntrMode irq_state;
        s32 cmd_result;

        OS_ReadMessage4(msg_queue, &cmd_pkt, SOCL_BLOCK_FLAG_WAIT);
        if (!cmd_pkt)
            return;
        cmd_result = cmd_pkt->handler(cmd_pkt);
        irq_state = OS_DisableInterrupts();
        OS_DisableScheduler4();
        OS_ReceiveMessage4(msg_queue, 0, 0);
        if (cmd_pkt->socket)
            cmd_pkt->socket->last_result = cmd_result;
        if (cmd_pkt->reply_queue)
            OS_SendMessage4(cmd_pkt->reply_queue, NNS4_PTR(cmd_result), 0);
        SOCLi_FreeCommandPacket4(cmd_pkt);
        OS_EnableScheduler4();
        OS_RestoreInterrupts(irq_state);
    }
}

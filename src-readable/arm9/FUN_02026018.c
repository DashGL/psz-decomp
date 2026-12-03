// FUN_02026018 - readable. matched: src/arm9/FUN_02026018.c
/* Execute a command packet on a pipe, waiting on a stack reply queue for blocking commands. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_ExecCommandPacket(SoclCommandPipe *pipe, SoclCmdPacket3 *pkt)
{
    s32 reply_status;
    s32 msg_slot;
    u8 reply_queue[0x20];

    if (pkt->flag_block == NNS3_MSG_BLOCK) {
        OS_InitMessageQueue(reply_queue, &msg_slot, 1);
        pkt->reply_queue = reply_queue;
        SOCLi_SendCommandPacket(pipe, pkt);
        OS_ReceiveMessage(reply_queue, &reply_status, NNS3_MSG_BLOCK);
    } else {
        pkt->reply_queue = 0;
        reply_status = SOCLi_SendCommandPacket(pipe, pkt);
    }
    return reply_status;
}

// FUN_02025fb4 - readable. matched: src/arm9/FUN_02025fb4.c
/* Enqueue a command packet onto a pipe message queue, freeing the packet on failure. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_SendCommandPacket(SoclCommandPipe *pipe, SoclCmdPacket3 *pkt)
{
    s32 sent = OS_SendMessage(pipe, pkt, NNS3_SOCL_MSG_FLAGS(pkt));

    if (!sent)
        SOCLi_FreeCommandPacket(pkt);
    return NNS3_SOCL_SEND_RESULT(sent);
}

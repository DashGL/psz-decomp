// FUN_02025f18 - readable. matched: src/arm9/FUN_02025f18.c
/* Dequeue a free SOCL command packet from the global pool message queue. */
#include "psz_nns_arm_v3.h"

SoclCmdPacket3 *SOCLi_AllocCommandPacket(s32 block_flag)
{
    void *packet;

    if (OS_ReceiveMessage(g_SoclCmdPoolQueueD, &packet, block_flag))
        return packet;
    return 0;
}

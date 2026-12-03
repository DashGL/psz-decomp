// FUN_02025f80 - readable. matched: src/arm9/FUN_02025f80.c
/* Return a SOCL command packet back to the global free pool message queue. */
#include "psz_nns_arm_v3.h"

void SOCLi_FreeCommandPacket(SoclCmdPacket3 *pkt)
{
    if (pkt)
        OS_SendMessage(g_SoclCmdPoolQueueD, pkt, NNS3_MSG_NOBLOCK);
}

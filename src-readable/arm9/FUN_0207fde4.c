// FUN_0207fde4 - readable. matched: src/arm9/FUN_0207fde4.c
/* Build and transmit an 8-byte stage-ready packet carrying session data word 2. */
#include <psz_status.h>

void StageNet_SendReadyPacket(void)
{
    StageNetReadyPacket pkt;

    NetPacket_InitHeader(&pkt);
    pkt.session_val = STATUS_AILMENT_NONE_U32;
    NetPacket_SetMeta(&pkt, STAGE_NET_READY_GROUP, STAGE_NET_READY_SUB,
                      STAGE_NET_READY_SIZE);
    pkt.session_val = g_StageNetSessionData[2];
    NetSession_SendPacket(&pkt);
}

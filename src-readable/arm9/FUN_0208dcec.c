// FUN_0208dcec - readable. matched: src/arm9/FUN_0208dcec.c
/* Broadcast a special-wait cancellation packet (command 16) with cleared active and charge flags. */
#include <psz_net.h>

void NetSync_SendSpecialCancel(void *unused_ctx, u32 source_id, u32 target_id)
{
    NetSpecialWaitPkt pkt;

    NetSync_InitSpecialPacket(&pkt);
    pkt.source_id = source_id;
    pkt.target_id = target_id;
    pkt.active_flag = 0;
    pkt.charge_pct = 0;
    NetSession_SendPacket(&pkt);
}

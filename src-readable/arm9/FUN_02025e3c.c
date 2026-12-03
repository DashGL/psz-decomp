// FUN_02025e3c - readable. matched: src/arm9/FUN_02025e3c.c
/* Allocate and populate the global SOCL command packet pool and message queue. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_InitCommandPacketPool(s32 packet_count)
{
    s32 queue_bytes = NNS3_ROUND_UP_4(packet_count << 2);
    s32 pool_bytes = NNS3_ROUND_UP_4(packet_count * SOCL_CMD_PACKET_SIZE);
    u8 *base = g_SoclConfig->alloc_fn(pool_bytes + queue_bytes);
    u8 *pkt_cursor;

    if (!base)
        return -1;
    OS_InitMessageQueue(g_SoclCmdPoolQueue, base, packet_count);
    pkt_cursor = base + queue_bytes;
    while (packet_count > 0) {
        SOCLi_FreeCommandPacket(NNS3_PTR(pkt_cursor));
        packet_count--;
        pkt_cursor += SOCL_CMD_PACKET_SIZE;
    }
    g_SoclCmdPoolBuf = base;
    return 0;
}

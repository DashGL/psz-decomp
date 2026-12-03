// FUN_020218ac - readable. matched: src/arm9/FUN_020218ac.c
/* Queue a received link-layer frame into the CPS RX ring and wake the RX thread. */
#include "psz_nns_arm_v3.h"

void CPSi_QueueRxPacket(s32 src_mac, s32 dst_mac, s32 payload, s32 payload_len)
{
    CPSi_PushRxRingFrame(src_mac, dst_mac, payload, payload_len, 0, 0);
    if (!g_CpsState.rx_thread)
        return;
    if (OS_IsThreadTerminated(g_CpsState.rx_thread))
        return;
    OS_WakeupThreadDirect(g_CpsState.rx_thread);
}

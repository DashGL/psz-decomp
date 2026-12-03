// FUN_0202fdb4 - readable. matched: src/arm9/FUN_0202fdb4.c
/* Dispatch a received DCF Ethernet frame to the registered WCM receive callback if installed. */
#include <psz_nns_arm_v2.h>

void WCMi_DcfRecvCallback(WcmDcfRxFrame *frame)
{
    WcmDcfRecvHook hook = g_WcmDcfState.recv_hook;

    if (hook)
        hook(frame->dst_mac, frame->src_mac, frame->payload, frame->payload_len);
}

// FUN_0202165c - readable. matched: src/arm9/FUN_0202165c.c
/* Stamp the local MAC address into an Ethernet frame and transmit it via WCM DCF. */
#include "psz_nns_arm_v3.h"

void CPSi_SendLinkFrame(CpsEthFrame *frame, s32 frame_len, s32 tx_opt0, s32 tx_opt1)
{
    MI_CpuCopy8(k_CpsLocalMacAddr, frame->src_mac, CPS_ETH_MAC_LEN);
    g_CpsState.tx_error_flag = WCMi_DcfSend(frame->dst_mac, frame->src_mac, frame_len - CPS_ETH_MAC_LEN, tx_opt0, tx_opt1) < 0;
}
